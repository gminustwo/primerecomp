package io.github.primerecomp;

import android.content.ContentResolver;
import android.content.Context;
import android.database.Cursor;
import android.net.Uri;
import android.os.ParcelFileDescriptor;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.util.Log;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.nio.channels.FileChannel;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;

/**
 * The player's own files, which Android hands an app only through its pickers: the folder with the game's exefs and romfs
 * looked through and copied into the app's own (runtime/android_files.h). A folder is found as the computers' setup finds
 * it (runtime/ui/launcher.mm find_game): exefs by its main and main.npdm, romfs by its Worlds folder.
 */
final class PhoneFiles {
    private static final String TAG = "Reprimed";
    private static final String[] COLUMNS = {Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME,
                                             Document.COLUMN_MIME_TYPE, Document.COLUMN_SIZE};

    private static final class Entry {
        String id, name;
        boolean folder;
        long size;
    }

    private static Uri tree;             // the folder looked through last
    private static List<Entry> exefs, romfs;  // what those two folders hold
    private static boolean one;          // (both in one folder, told apart by the exefs' own names)
    private static boolean unusable;
    private static final List<Entry> packages = new ArrayList<>();

    private static List<Entry> list(ContentResolver from, String folder) {
        final List<Entry> all = new ArrayList<>();
        final Uri children = DocumentsContract.buildChildDocumentsUriUsingTree(tree, folder);
        try (Cursor c = from.query(children, COLUMNS, null, null, null)) {
            while (c != null && c.moveToNext()) {
                final Entry e = new Entry();
                e.id = c.getString(0);
                e.name = c.getString(1);
                e.folder = Document.MIME_TYPE_DIR.equals(c.getString(2));
                e.size = c.isNull(3) ? 0 : c.getLong(3);
                if (e.id != null && e.name != null) all.add(e);
            }
        }
        return all;
    }

    private static Entry find(List<Entry> in, String name, boolean folder) {
        for (Entry e : in) if (e.folder == folder && e.name.equals(name)) return e;
        return null;
    }

    /** main, main.npdm, rtld, sdk, subsdk0-9 */
    private static boolean isExefs(String name) {
        return name.equals("main") || name.equals("main.npdm") || name.equals("rtld") || name.equals("sdk")
            || name.matches("subsdk[0-9]");
    }

    private static void look(ContentResolver from, String folder, int depth) {
        if (depth > 4 || (exefs != null && romfs != null)) return;
        final List<Entry> here = list(from, folder);
        final boolean e = exefs == null && find(here, "main", false) != null && find(here, "main.npdm", false) != null;
        final boolean r = romfs == null && find(here, "Worlds", true) != null;
        if (e) exefs = here;
        if (r) romfs = here;
        one |= e && r;
        here.sort((a, b) -> a.name.compareTo(b.name));
        for (Entry x : here) {
            final String name = x.name.toLowerCase(Locale.ROOT);
            if (x.folder) continue;
            if (name.matches(".*\\.(xci|nsp|nca|nsz|xcz)")) unusable = true;
            if (depth == 0 && name.endsWith(".nup")) packages.add(x);
        }
        for (Entry x : here) if (x.folder && !x.name.equals("Worlds") && !x.name.startsWith(".") && !r) look(from, x.id, depth + 1);
    }

    private static long bytes(ContentResolver from, List<Entry> all) {
        long n = 0;
        for (Entry e : all) n += e.folder ? bytes(from, list(from, e.id)) : e.size;
        return n;
    }

    /** "exefs romfs unusable bytes package" ({@link PrimeActivity#openTree}) */
    static synchronized String open(Context context, String uri) {
        final ContentResolver from = context.getContentResolver();
        tree = Uri.parse(uri);
        exefs = romfs = null;
        one = unusable = false;
        packages.clear();
        look(from, DocumentsContract.getTreeDocumentId(tree), 0);
        final long size = exefs != null && romfs != null ? bytes(from, romfs) + (one ? 0 : bytes(from, exefs)) : 0;
        final String nup = packages.size() == 1 ? DocumentsContract.buildDocumentUriUsingTree(tree, packages.get(0).id).toString() : "";
        return (exefs != null ? 1 : 0) + " " + (romfs != null ? 1 : 0) + " " + (unusable ? 1 : 0) + " " + size + " " + nup;
    }

    static int openFile(Context context, Uri uri) throws IOException {
        final ParcelFileDescriptor f = context.getContentResolver().openFileDescriptor(uri, "r");
        return f == null ? -1 : f.detachFd();
    }

    static int openMain(Context context) throws IOException {
        final Entry main = exefs == null ? null : find(exefs, "main", false);
        return main == null ? -1 : openFile(context, DocumentsContract.buildDocumentUriUsingTree(tree, main.id));
    }

    private static long done;

    private static void copy(ContentResolver from, List<Entry> all, File to, boolean report, int keep) throws IOException {
        if (!to.isDirectory() && !to.mkdirs()) throw new IOException("can't make " + to.getName());
        for (Entry e : all) {
            if (keep != 0 && !e.folder && isExefs(e.name) != (keep == 1)) continue;
            if (e.name.contains("/") || e.name.equals("..") || e.name.equals(".")) throw new IOException("a file named " + e.name);
            final File out = new File(to, e.name);
            if (e.folder) {
                if (keep != 1) copy(from, list(from, e.id), out, report, 0);
                continue;
            }
            final Uri uri = DocumentsContract.buildDocumentUriUsingTree(tree, e.id);
            try (ParcelFileDescriptor f = from.openFileDescriptor(uri, "r")) {
                if (f == null) throw new IOException("can't read " + e.name);
                try (FileChannel in = new FileInputStream(f.getFileDescriptor()).getChannel();
                     FileChannel o = new FileOutputStream(out).getChannel()) {
                    long at = 0;
                    for (long n; (n = o.transferFrom(in, at, 8 << 20)) > 0; ) {
                        at += n;
                        done += n;
                        if (report) PrimeActivity.copied(done);
                    }
                    if (e.size > 0 && at != e.size) throw new IOException(e.name + ": " + at + " of " + e.size + " bytes");
                }
            }
        }
    }

    static boolean copy(Context context, boolean data, String to) {
        final List<Entry> all = data ? romfs : exefs;
        if (all == null) return false;
        done = 0;
        try {
            copy(context.getContentResolver(), all, new File(to), data, one ? (data ? 2 : 1) : 0);
            return true;
        } catch (IOException | RuntimeException e) {
            Log.e(TAG, "copying the game files: " + e);
            return false;
        }
    }

    private PhoneFiles() {}
}
