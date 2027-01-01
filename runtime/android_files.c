// See android_files.h.
#include "android_files.h"

#ifdef __ANDROID__
#include <SDL3/SDL.h>
#include <SDL3/SDL_system.h>
#include <dlfcn.h>
#include <jni.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rt.h"

const char *android_private_dir(void) { return SDL_GetAndroidInternalStoragePath(); }

bool android_app_library(const char *name, char *out, size_t n) {
    Dl_info in;
    if (!dladdr((void *)android_app_library, &in) || !in.dli_fname) return false;  // (libmain.so's own path)
    const char *s = strrchr(in.dli_fname, '/');
    return s && (size_t)snprintf(out, n, "%.*s/%s", (int)(s - in.dli_fname), in.dli_fname, name) < n && access(out, R_OK) == 0;
}

// PrimeActivity's class and one of its static methods. The thread is attached to Java by SDL_GetAndroidJNIEnv.
static jclass app_class(JNIEnv *e) {
    static jclass kept;
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_lock(&lock);
    if (!kept) {
        jobject activity = (jobject)SDL_GetAndroidActivity();
        if (activity) {
            jclass c = (*e)->GetObjectClass(e, activity);
            kept = (*e)->NewGlobalRef(e, c);
            (*e)->DeleteLocalRef(e, c);
            (*e)->DeleteLocalRef(e, activity);
        }
    }
    pthread_mutex_unlock(&lock);
    return kept;
}
static JNIEnv *method(const char *name, const char *sig, jclass *c, jmethodID *m) {
    JNIEnv *e = (JNIEnv *)SDL_GetAndroidJNIEnv();
    if (!e || !(*c = app_class(e))) return NULL;
    *m = (*e)->GetStaticMethodID(e, *c, name, sig);
    if (*m) return e;
    (*e)->ExceptionClear(e);
    LOG("[android] no %s%s in the app\n", name, sig);
    return NULL;
}
static bool threw(JNIEnv *e, const char *what) {
    if (!(*e)->ExceptionCheck(e)) return false;
    (*e)->ExceptionDescribe(e);  // (logcat)
    (*e)->ExceptionClear(e);
    LOG("[android] %s failed\n", what);
    return true;
}

static void (*g_picked)(const char *);
void android_pick(bool folder, void (*picked)(const char *)) {
    jclass c;
    jmethodID m;
    JNIEnv *e = method("pick", "(Z)V", &c, &m);
    if (!e) return;
    g_picked = picked;
    (*e)->CallStaticVoidMethod(e, c, m, (jboolean)folder);
    threw(e, "the system's picker");
}
JNIEXPORT void JNICALL Java_io_github_primerecomp_PrimeActivity_picked(JNIEnv *e, jclass c, jstring uri) {
    (void)c;
    const char *s = uri ? (*e)->GetStringUTFChars(e, uri, NULL) : NULL;
    if (s && g_picked) g_picked(s);
    if (s) (*e)->ReleaseStringUTFChars(e, uri, s);
}

void android_label(const char *uri, char *out, size_t n) {
    const char *s = strrchr(uri, '/');
    size_t k = 0;
    for (s = s ? s + 1 : uri; *s && k + 1 < n; s++) {
        unsigned v;
        if (*s == '%' && sscanf(s + 1, "%2x", &v) == 1 && s[1] && s[2]) out[k++] = (char)v, s += 2;
        else out[k++] = *s;
    }
    out[k] = 0;
    char *colon = strchr(out, ':');  // ("primary:Download/Prime")
    if (colon && colon[1]) memmove(out, colon + 1, strlen(colon + 1) + 1);
}

static int call_int(const char *name, const char *uri) {
    jclass c;
    jmethodID m;
    JNIEnv *e = method(name, "(Ljava/lang/String;)I", &c, &m);
    if (!e) return -1;
    jstring s = (*e)->NewStringUTF(e, uri);
    int r = (*e)->CallStaticIntMethod(e, c, m, s);
    if (threw(e, name)) r = -1;
    (*e)->DeleteLocalRef(e, s);
    return r;
}
int android_open(const char *uri) { return call_int("openFile", uri); }
int android_tree_main(void) { return call_int("openTreeMain", ""); }

bool android_tree_open(const char *uri, AndroidTree *t) {
    memset(t, 0, sizeof *t);
    jclass c;
    jmethodID m;
    // "exefs romfs unusable bytes package"
    JNIEnv *e = method("openTree", "(Ljava/lang/String;)Ljava/lang/String;", &c, &m);
    if (!e) return false;
    jstring s = (*e)->NewStringUTF(e, uri), r = (jstring)(*e)->CallStaticObjectMethod(e, c, m, s);
    bool ok = !threw(e, "reading the chosen folder") && r;
    if (ok) {
        const char *v = (*e)->GetStringUTFChars(e, r, NULL);
        int a = 0, b = 0, u = 0;
        unsigned long long bytes = 0;
        ok = sscanf(v, "%d %d %d %llu %1023s", &a, &b, &u, &bytes, t->package) >= 4;
        t->exefs = a, t->romfs = b, t->unusable = u, t->bytes = bytes;
        (*e)->ReleaseStringUTFChars(e, r, v);
    }
    if (r) (*e)->DeleteLocalRef(e, r);
    (*e)->DeleteLocalRef(e, s);
    return ok;
}

static void (*g_copy_progress)(uint64_t, uint64_t);  // (of the romfs: one copy at a time)
JNIEXPORT void JNICALL Java_io_github_primerecomp_PrimeActivity_copied(JNIEnv *e, jclass c, jlong done) {
    (void)e, (void)c;
    if (g_copy_progress) g_copy_progress((uint64_t)done, 0);
}
bool android_tree_copy(bool romfs, const char *to, void (*progress)(uint64_t, uint64_t)) {
    jclass c;
    jmethodID m;
    JNIEnv *e = method("copyTree", "(ZLjava/lang/String;)Z", &c, &m);
    if (!e) return false;
    g_copy_progress = progress;
    jstring s = (*e)->NewStringUTF(e, to);
    bool ok = (*e)->CallStaticBooleanMethod(e, c, m, (jboolean)romfs, s);
    if (threw(e, "copying the game files")) ok = false;
    (*e)->DeleteLocalRef(e, s);
    return ok;
}

static void work(const char *name, const char *text, int percent) {
    jclass c;
    jmethodID m;
    JNIEnv *e = method(name, "(Ljava/lang/String;I)V", &c, &m);
    if (!e) return;
    jstring s = (*e)->NewStringUTF(e, text);
    (*e)->CallStaticVoidMethod(e, c, m, s, (jint)percent);
    threw(e, "the setup's notification");
    (*e)->DeleteLocalRef(e, s);
}
void android_work(const char *text, int percent) { work("work", text, percent); }
void android_work_over(const char *text) { work("workOver", text, 0); }
#endif
