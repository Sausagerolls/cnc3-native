package io.github.sausagerolls.cnc3;

import android.graphics.*;
import java.io.RandomAccessFile;
import java.util.*;

/** Text drawing for the game, called from font_android.c. A glyph number is simply the character. */
class Fonts {
  static final Map<String, Typeface> added = new HashMap<>(); static final List<Paint> open = new ArrayList<>();

  /** Makes a font file available under the family names it contains. */
  static boolean add(String path) {
    try (RandomAccessFile f = new RandomAccessFile(path, "r")) {
      Typeface face = Typeface.createFromFile(path); boolean any = false; f.seek(4); int tables = f.readUnsignedShort();
      for (int i = 0; i < tables; i++) {
        f.seek(12 + 16 * i); if (f.readInt() != 0x6e616d65) continue; f.readInt(); long at = f.readInt() & 0xffffffffL; f.seek(at + 2); int count = f.readUnsignedShort(); long text = at + f.readUnsignedShort();
        for (int k = 0; k < count; k++) {
          f.seek(at + 6 + 12 * k); int platform = f.readUnsignedShort(); f.readInt(); int id = f.readUnsignedShort(), length = f.readUnsignedShort(), offset = f.readUnsignedShort(); if (id != 1 && id != 4) continue;
          byte[] b = new byte[length]; f.seek(text + offset); f.readFully(b); synchronized (open) { added.put(new String(b, platform == 1 ? "ISO-8859-1" : "UTF-16BE").toLowerCase(Locale.ROOT), face); } any = true;
        }
      }
      return any;
    } catch (Exception e) { return false; }
  }

  /** height as in Windows: negative is the em size, positive the height of a line. size gets height, ascent, descent, internal, external, average, widest. */
  static int open(String name, int height, boolean bold, boolean italic, int[] size) {
    Paint p = new Paint(Paint.ANTI_ALIAS_FLAG | Paint.SUBPIXEL_TEXT_FLAG | Paint.LINEAR_TEXT_FLAG); Typeface t; synchronized (open) { t = added.get(name.toLowerCase(Locale.ROOT)); }
    p.setTypeface(Typeface.create(t != null ? t : Typeface.SANS_SERIF, (bold ? Typeface.BOLD : 0) | (italic ? Typeface.ITALIC : 0))); float em = height < 0 ? -height : height > 0 ? height : 12; Paint.FontMetrics m;
    if (height > 0) { p.setTextSize(1000); m = p.getFontMetrics(); if (m.descent > m.ascent) em = height * 1000f / (m.descent - m.ascent); }
    p.setTextSize(em); m = p.getFontMetrics(); size[1] = (int) Math.ceil(-m.ascent); size[2] = (int) Math.ceil(m.descent); size[0] = size[1] + size[2]; size[3] = Math.max(0, size[0] - Math.round(em)); size[4] = Math.round(m.leading); size[5] = Math.round(p.measureText("x")); size[6] = (int) Math.ceil(p.measureText("W") * 1.3f);
    synchronized (open) { for (int i = 0; i < open.size(); i++) if (open.get(i) == null) { open.set(i, p); return i; } open.add(p); return open.size() - 1; }
  }
  static Paint paint(int id) { synchronized (open) { return open.get(id); } }
  static void close(int id) { synchronized (open) { open.set(id, null); } }
  static void missing(int id, char[] text) { Paint p = paint(id); for (int i = 0; i < text.length; i++) if (text[i] < 32 || !p.hasGlyph(String.valueOf(text[i]))) text[i] = 0xffff; }
  static int advance(Paint p, char c) { return c == 0xffff ? 0 : Math.round(p.measureText(String.valueOf(c))); }
  static void widths(int id, char c, int[] out) {
    Paint p = paint(id); int w = advance(p, c); Rect r = new Rect(); if (c != 0xffff) p.getTextBounds(String.valueOf(c), 0, 1, r); if (r.width() <= 0) { out[0] = 0; out[1] = Math.max(w, 1); out[2] = 0; return; } out[0] = r.left; out[1] = r.width(); out[2] = w - r.left - r.width();
  }
  /** Coverage of the text, one byte per point, rows from the top. */
  static byte[] draw(int id, char[] text, int x, int y, int w, int h) {
    Paint p = paint(id); Bitmap b = Bitmap.createBitmap(w, h, Bitmap.Config.ALPHA_8); Canvas c = new Canvas(b); for (char g : text) { if (g != 0xffff) c.drawText(String.valueOf(g), x, y, p); x += advance(p, g); }
    java.nio.ByteBuffer raw = java.nio.ByteBuffer.allocate(b.getRowBytes() * h); b.copyPixelsToBuffer(raw); byte[] out = new byte[w * h]; for (int i = 0; i < h; i++) System.arraycopy(raw.array(), i * b.getRowBytes(), out, i * w, w); b.recycle(); return out;
  }
}
