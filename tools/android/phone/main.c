/* The Android app's own game code generator (../phone_tools.sh): the program Setup starts on the phone in place of the
   computers' primegen (runtime/gamebuild.c). A Python of its own around tools/gen_window.py. Android runs programs only
   from the folder an app's libraries are installed in, and puts only files named lib*.so there: this is libprimegen.so;
   Python's own files and everything the build needs are libprimegen_files.so (a zip), and Python's modules in C
   libprimepy.<name>.so (start.py finds them). */
#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* An LZ4 block unpacked (the console's programs are packed with it; the computers' Python has a package for it). Every
   length is checked against both buffers. -1: damaged. */
static Py_ssize_t unpack_lz4(const unsigned char *s, Py_ssize_t n, unsigned char *d, Py_ssize_t cap) {
    Py_ssize_t i = 0, o = 0;
    while (i < n) {
        const unsigned token = s[i++];
        Py_ssize_t len = token >> 4;
        if (len == 15) {
            unsigned char b;
            do {
                if (i >= n) return -1;
                len += b = s[i++];
            } while (b == 255);
        }
        if (len > n - i || len > cap - o) return -1;
        memcpy(d + o, s + i, (size_t)len);
        i += len, o += len;
        if (i == n) break;   /* (the last sequence has no copy) */
        if (n - i < 2) return -1;
        const Py_ssize_t back = s[i] | s[i + 1] << 8;
        i += 2;
        len = (token & 15) + 4;
        if ((token & 15) == 15) {
            unsigned char b;
            do {
                if (i >= n) return -1;
                len += b = s[i++];
            } while (b == 255);
        }
        if (back == 0 || back > o || len > cap - o) return -1;
        for (Py_ssize_t k = 0; k < len; k++, o++) d[o] = d[o - back];
    }
    return o;
}

static PyObject *lz4_decompress(PyObject *self, PyObject *args) {
    Py_buffer in;
    Py_ssize_t size;
    (void)self;
    if (!PyArg_ParseTuple(args, "y*n", &in, &size)) return NULL;
    PyObject *out = size >= 0 ? PyBytes_FromStringAndSize(NULL, size) : NULL;
    const Py_ssize_t got = out ? unpack_lz4(in.buf, in.len, (unsigned char *)PyBytes_AS_STRING(out), size) : -1;
    PyBuffer_Release(&in);
    if (got < 0 || (got != size && _PyBytes_Resize(&out, got) != 0)) {
        Py_XDECREF(out);
        if (!PyErr_Occurred()) PyErr_SetString(PyExc_ValueError, "damaged LZ4 data");
        return NULL;
    }
    return out;
}

static PyMethodDef lz4_methods[] = {{"decompress", lz4_decompress, METH_VARARGS, NULL}, {NULL, NULL, 0, NULL}};
static struct PyModuleDef lz4_module = {PyModuleDef_HEAD_INIT, "_primelz4", NULL, -1, lz4_methods, NULL, NULL, NULL, NULL};
static PyObject *lz4_init(void) { return PyModule_Create(&lz4_module); }

static void check(PyStatus s) {
    if (PyStatus_Exception(s)) Py_ExitStatusException(s);
}

int main(int argc, char **argv) {
    char own[4096], files[4200];
    const ssize_t n = readlink("/proc/self/exe", own, sizeof own - 1);
    if (n <= 0) return 1;
    own[n] = 0;
    snprintf(files, sizeof files, "%.*s/libprimegen_files.so", (int)(strrchr(own, '/') - own), own);

    PyImport_AppendInittab("_primelz4", lz4_init);
    PyPreConfig before;
    PyPreConfig_InitIsolatedConfig(&before);
    before.utf8_mode = 1;
    check(Py_PreInitialize(&before));
    PyConfig c;
    PyConfig_InitIsolatedConfig(&c);
    c.site_import = 0;
    c.write_bytecode = 0;
    c.parse_argv = 0;
    c.module_search_paths_set = 1;
    check(PyConfig_SetBytesArgv(&c, argc, argv));
    check(PyConfig_SetBytesString(&c, &c.executable, own));
    check(PyConfig_SetBytesString(&c, &c.home, files));
    wchar_t *zip = Py_DecodeLocale(files, NULL);
    if (!zip) return 1;
    check(PyWideStringList_Append(&c.module_search_paths, zip));
    check(Py_InitializeFromConfig(&c));
    PyConfig_Clear(&c);
    const int failed = PyRun_SimpleString("import start\nstart.start()\n");   /* (sys.exit ends it here) */
    return Py_FinalizeEx() < 0 || failed ? 1 : 0;
}
