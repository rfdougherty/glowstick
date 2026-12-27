# PlatformIO pre-script (Pico build): turns data/index.html into a C++ header, since the
# arduino-pico platform has no board_build.embed_txtfiles. The header goes in the build directory.
Import("env")  # noqa: F821
import os

src = os.path.join(env["PROJECT_DIR"], "data", "index.html")  # noqa: F821
out_dir = os.path.join(env.subst("$BUILD_DIR"), "generated")  # noqa: F821
out = os.path.join(out_dir, "index_html.h")
os.makedirs(out_dir, exist_ok=True)
html = open(src, encoding="utf-8").read()
delim = "glowhtml"
assert ")" + delim + '"' not in html
text = "// Generated from data/index.html by tools/embed_html.py. Do not edit.\n#pragma once\n"
text += 'static const char index_html_start[] = R"' + delim + "(" + html + ")" + delim + '";\n'
if not os.path.exists(out) or open(out, encoding="utf-8").read() != text:
    open(out, "w", encoding="utf-8").write(text)
env.Append(CPPPATH=[out_dir])  # noqa: F821
