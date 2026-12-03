# Embed the editable HTML into flash memory before PlatformIO builds the firmware.
from pathlib import Path
Import("env")
root = Path(env.subst("$PROJECT_DIR"))
page = (root / "website" / "index.html").read_text(encoding="utf-8")
assert ')LWHTML"' not in page
header = '#pragma once\nconst char PAGE[] PROGMEM = R"LWHTML(\n' + page + ')LWHTML";\n'
output = root / "src" / "webpage.h"
if not output.exists() or output.read_text(encoding="utf-8") != header:
    output.write_text(header, encoding="utf-8")
