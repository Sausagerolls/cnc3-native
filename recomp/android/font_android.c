// Android version of font.h: Fonts.java draws the text. A glyph number is simply the character.
#include "font.h"
#include <jni.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
typedef struct { int id; FontSize size; } Font;
static JavaVM *vm; static jclass k; static pthread_key_t leaving; static jmethodID add, open_, close_, missing, widths, draw;
static void left(void *_) { (*vm)->DetachCurrentThread(vm); }
JNIEXPORT jint JNI_OnLoad(JavaVM *v, void *_) {
  JNIEnv *e; vm = v; if ((*v)->GetEnv(v, (void **)&e, JNI_VERSION_1_6)) return -1; k = (*e)->NewGlobalRef(e, (*e)->FindClass(e, "io/github/sausagerolls/cnc3/Fonts")); pthread_key_create(&leaving, left);
  add = (*e)->GetStaticMethodID(e, k, "add", "(Ljava/lang/String;)Z"); open_ = (*e)->GetStaticMethodID(e, k, "open", "(Ljava/lang/String;IZZ[I)I"); close_ = (*e)->GetStaticMethodID(e, k, "close", "(I)V"); missing = (*e)->GetStaticMethodID(e, k, "missing", "(I[C)V"); widths = (*e)->GetStaticMethodID(e, k, "widths", "(IC[I)V"); draw = (*e)->GetStaticMethodID(e, k, "draw", "(I[CIIII)[B"); return JNI_VERSION_1_6;
}
static JNIEnv *env(void) { JNIEnv *e = 0; if ((*vm)->GetEnv(vm, (void **)&e, JNI_VERSION_1_6)) { (*vm)->AttachCurrentThread(vm, &e, 0); pthread_setspecific(leaving, e); } (*e)->PushLocalFrame(e, 16); return e; }
static void done(JNIEnv *e) { if ((*e)->ExceptionCheck(e)) { (*e)->ExceptionDescribe(e); (*e)->ExceptionClear(e); } (*e)->PopLocalFrame(e, 0); }
static jcharArray chars(JNIEnv *e, const unsigned short *t, int n) { jcharArray a = (*e)->NewCharArray(e, n); (*e)->SetCharArrayRegion(e, a, 0, n, t); return a; }
int font_add(const char *path) { JNIEnv *e = env(); int r = (*e)->CallStaticBooleanMethod(e, k, add, (*e)->NewStringUTF(e, path)); done(e); return r; }
void *font_open(const char *face, int height, int weight, int italic) { JNIEnv *e = env(); Font *f = calloc(1, sizeof *f); jintArray s = (*e)->NewIntArray(e, 7); f->id = (*e)->CallStaticIntMethod(e, k, open_, (*e)->NewStringUTF(e, face ? face : ""), height, weight >= 600, italic != 0, s); (*e)->GetIntArrayRegion(e, s, 0, 7, (jint *)&f->size); done(e); return f; }
void font_close(void *p) { if (!p) return; JNIEnv *e = env(); (*e)->CallStaticVoidMethod(e, k, close_, ((Font *)p)->id); done(e); free(p); }
void font_size(void *p, FontSize *out) { *out = ((Font *)p)->size; }
void font_glyphs(void *p, const unsigned short *t, int n, unsigned short *g) { if (n < 1) return; JNIEnv *e = env(); jcharArray a = chars(e, t, n); (*e)->CallStaticVoidMethod(e, k, missing, ((Font *)p)->id, a); (*e)->GetCharArrayRegion(e, a, 0, n, g); done(e); }
void font_widths(void *p, unsigned short g, int *a, int *b, int *c) { JNIEnv *e = env(); jintArray r = (*e)->NewIntArray(e, 3); jint v[3]; (*e)->CallStaticVoidMethod(e, k, widths, ((Font *)p)->id, (jchar)g, r); (*e)->GetIntArrayRegion(e, r, 0, 3, v); done(e); *a = v[0]; *b = v[1]; *c = v[2]; }
void font_draw(void *p, const unsigned short *g, int n, int x, int y, unsigned char *cover, int w, int h) {
  if (n < 1 || w < 1 || h < 1) return; JNIEnv *e = env(); jbyteArray r = (*e)->CallStaticObjectMethod(e, k, draw, ((Font *)p)->id, chars(e, g, n), x, y, w, h);
  if (!(*e)->ExceptionCheck(e) && r) { jbyte *b = (*e)->GetByteArrayElements(e, r, 0); for (int i = 0; i < w * h; i++) cover[i] |= b[i]; (*e)->ReleaseByteArrayElements(e, r, b, JNI_ABORT); } done(e);
}
