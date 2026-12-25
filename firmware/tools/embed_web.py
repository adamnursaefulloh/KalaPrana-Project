# Dijalankan otomatis oleh PlatformIO sebelum build.
# web/index.html  ->  include/webpage.h  (disimpan di flash sebagai PROGMEM)
import os
Import("env")  # noqa: F821  (disediakan PlatformIO)

root = env.subst("$PROJECT_DIR")  # noqa: F821
src = os.path.join(root, "web", "index.html")
dst = os.path.join(root, "include", "webpage.h")

with open(src, encoding="utf-8") as f:
    html = f.read()
if ')KALA"' in html:
    raise SystemExit("index.html tidak boleh mengandung teks: )KALA\"")

out = ('#pragma once\n#include <pgmspace.h>\n\n'
       '// FILE OTOMATIS dari web/index.html, jangan diedit manual.\n'
       'const char PAGE[] PROGMEM = R"KALA(' + html + ')KALA";\n')

old = open(dst, encoding="utf-8").read() if os.path.exists(dst) else ""
if old != out:
    with open(dst, "w", encoding="utf-8") as f:
        f.write(out)
    print("embed_web: webpage.h diperbarui (%d byte)" % len(html.encode()))
