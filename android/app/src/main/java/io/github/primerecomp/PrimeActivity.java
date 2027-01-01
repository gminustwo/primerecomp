package io.github.primerecomp;

import android.os.Bundle;
import android.system.Os;
import android.util.Log;

import org.libsdl.app.SDLActivity;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;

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

    // The runtime's LARECOMP_* test switches are environment variables, which an app can't be started with: a test
    // build (tools/android/apk.sh --test) takes them from test.env in the data root, a KEY=value on each line.
    private void testEnvironment() {
        try (BufferedReader in = new BufferedReader(new FileReader(new File(getExternalFilesDir(null), "test.env")))) {
            for (String line; (line = in.readLine()) != null; ) {
                int eq = line.indexOf('=');
                if (eq > 0 && !line.startsWith("#")) Os.setenv(line.substring(0, eq), line.substring(eq + 1).trim(), true);
            }
        } catch (Exception e) {
            Log.i("PrimeRecomp", "test.env: " + e);
        }
    }
}
