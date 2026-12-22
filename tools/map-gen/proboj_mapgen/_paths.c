/* Optional breadth-first search for the one-byte grids built by paths.py. */
#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <stdint.h>
#include <string.h>

/* A closed border makes all four neighbor indices safe. Each source and each
 * newly discovered cell becomes closed before another cell can enqueue it.
 * The queue therefore contains at most n entries, each below 200 * 200. */
static int search(unsigned char *mark, uint16_t *queue, int n, int w, int limit,
                  int *first) {
    const int offsets[] = {-1, 1, -w, w};
    int head = 0, tail = 0, remaining = 0;
    for (int x = 0; x < w; ++x) {
        if (mark[x] || mark[n - w + x]) return -1;
    }
    for (int row = w; row < n - w; row += w) {
        if (mark[row] || mark[row + w - 1]) return -1;
        for (int i = row + 1; i < row + w - 1; ++i) {
            if (mark[i] > 3) return -1;
            if (mark[i] == 2) ++remaining;
            if (mark[i] == 3) {
                mark[i] = 0;
                queue[tail++] = (uint16_t)i;
            }
        }
    }
    if (!remaining) return 0;
    for (int d = 1; head < tail && d <= limit; ++d) {
        const int end = tail;
        while (head < end) {
            const int pos = queue[head++];
            for (int k = 0; k < 4; ++k) {
                const int next = pos + offsets[k];
                if (!mark[next]) continue;
                if (mark[next] == 2) {
                    if (!*first) *first = d;
                    if (!--remaining) return d;
                }
                mark[next] = 0;
                queue[tail++] = (uint16_t)next;
            }
        }
    }
    return 0;
}

static PyObject *flood(PyObject *self, PyObject *args) {
    Py_buffer view;
    int w, limit, first = 0, last;
    (void)self;
    if (!PyArg_ParseTuple(args, "y*ii:flood", &view, &w, &limit)) return NULL;
    if (w < 3 || w > 200 || view.itemsize != 1 || view.len < w * 3 ||
            view.len > w * 200 || view.len % w != 0 || limit < 0) {
        PyBuffer_Release(&view);
        PyErr_SetString(PyExc_ValueError, "invalid byte grid dimensions or distance limit");
        return NULL;
    }
    const int n = (int)view.len;
    uint16_t *queue = PyMem_Malloc((size_t)n * (sizeof(*queue) + 1));
    if (queue == NULL) {
        PyBuffer_Release(&view);
        return PyErr_NoMemory();
    }
    /* Work on a private copy even when the caller provides a mutable buffer. */
    unsigned char *mark = (unsigned char *)(queue + n);
    memcpy(mark, view.buf, (size_t)n);
    PyBuffer_Release(&view);
    Py_BEGIN_ALLOW_THREADS
    last = search(mark, queue, n, w, limit, &first);
    Py_END_ALLOW_THREADS
    PyMem_Free(queue);
    if (last < 0) {
        PyErr_SetString(PyExc_ValueError, "invalid marker or open border");
        return NULL;
    }
    if (!last) Py_RETURN_NONE;
    return Py_BuildValue("(ii)", first, last);
}

static PyMethodDef methods[] = {
    {"flood", flood, METH_VARARGS, "Return the nearest and furthest target distances."},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef module = {
    PyModuleDef_HEAD_INIT, "_paths", NULL, -1, methods, NULL, NULL, NULL, NULL
};

PyMODINIT_FUNC PyInit__paths(void) {
    return PyModule_Create(&module);
}
