package io.github.primerecomp;

import android.Manifest;
import android.app.Activity;
import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.DocumentsContract;
import android.system.Os;
import android.util.Log;

import org.libsdl.app.SDLActivity;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;

// SDL's activity, with the libraries the runtime (libmain.so, which holds SDL_main) needs loaded first
public class PrimeActivity extends SDLActivity {
    @Override
    protected String[] getLibraries() {
        return new String[] {"c++_shared", "SDL3", "avutil", "swscale", "avcodec", "avformat", "main"};
    }

    @Override
    protected void onCreate(Bundle state) {
        if (BuildConfig.BUILD_TYPE.equals("playtest")) testEnvironment();
        super.onCreate(state);  // (loads the libraries: libmain.so reads some of these as it loads)
    }

    // ---- asked for by the runtime, from any thread (runtime/android_files.c)
    private static final int PICK = 0x5052, NOTIFY = 0x5053;
    private static boolean shown, asked;

    static native void picked(String uri);   // null: nothing chosen
    static native void copied(long bytes);

    /** The system's picker: a folder, or a file of any kind (Android knows no .nup) */
    static void pick(boolean folder) {
        final Activity a = (Activity) getContext();
        a.runOnUiThread(() -> {
            final Intent i = new Intent(folder ? Intent.ACTION_OPEN_DOCUMENT_TREE : Intent.ACTION_OPEN_DOCUMENT);
            if (!folder) i.addCategory(Intent.CATEGORY_OPENABLE).setType("*/*");
            i.putExtra(DocumentsContract.EXTRA_INITIAL_URI,
                       DocumentsContract.buildDocumentUri("com.android.externalstorage.documents", "primary:Download"));
            try {
                a.startActivityForResult(i, PICK);
            } catch (ActivityNotFoundException e) {
                Log.e("Reprimed", "no file picker on this device: " + e);
            }
        });
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        if (request != PICK) {
            super.onActivityResult(request, result, data);
            return;
        }
        final Uri uri = result == RESULT_OK && data != null ? data.getData() : null;
        if (uri != null) {
            try {  // (it stays readable when Android ends the app meanwhile)
                getContentResolver().takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION);
            } catch (SecurityException e) {
                Log.i("Reprimed", "not for good: " + e);
            }
        }
        picked(uri == null ? null : uri.toString());
    }

    static String openTree(String uri) { return PhoneFiles.open(getContext(), uri); }
    static boolean copyTree(boolean romfs, String to) { return PhoneFiles.copy(getContext(), romfs, to); }
    static int openFile(String uri) throws IOException { return PhoneFiles.openFile(getContext(), Uri.parse(uri)); }
    static int openTreeMain(String unused) throws IOException { return PhoneFiles.openMain(getContext()); }

    static void work(String text, int percent) {
        final Activity a = (Activity) getContext();
        if (Build.VERSION.SDK_INT >= 33 && !asked && shown) {  // (Android 13: no notification without asking)
            asked = true;
            if (a.checkSelfPermission(Manifest.permission.POST_NOTIFICATIONS) != PackageManager.PERMISSION_GRANTED)
                a.runOnUiThread(() -> a.requestPermissions(new String[] {Manifest.permission.POST_NOTIFICATIONS}, NOTIFY));
        }
        WorkService.show(a.getApplicationContext(), text, percent);
    }

    static void workOver(String text, int unused) { WorkService.over(getContext().getApplicationContext(), shown ? null : text); }

    @Override
    protected void onResume() {
        super.onResume();
        shown = true;
    }

    @Override
    protected void onPause() {
        shown = false;
        super.onPause();
    }

    // The runtime's LARECOMP_* test switches are environment variables, which an app can't be started with: a test
    // build (tools/android/apk.sh --test) takes them from test.env in the data root, a KEY=value on each line.
    private void testEnvironment() {
        try (BufferedReader in = new BufferedReader(new FileReader(new File(getExternalFilesDir(null), "test.env")))) {
            for (String line; (line = in.readLine()) != null; ) {
                int eq = line.indexOf('=');
                if (eq > 0 && !line.startsWith("#")) Os.setenv(line.substring(0, eq), line.substring(eq + 1).trim(), true);
            }
        } catch (Exception e) {
            Log.i("Reprimed", "test.env: " + e);
        }
    }
}
