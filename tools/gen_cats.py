#!/usr/bin/env python3
"""Convierte los dibujos de art/*.txt en cats.h para la pantalla OLED.

Cada dibujo es una cuadricula de 32x32: '#' = pixel encendido, '.' = apagado.
La pantalla SSD1306 guarda los pixeles en "paginas" de 8 filas: cada byte es
una columna de 8 pixeles verticales (bit 0 = el de arriba). Un icono de 32x32
son 4 paginas x 32 columnas = 128 bytes.

Uso:  python3 tools/gen_cats.py
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OUT = ROOT / "keyboards/dmqdesign/spin/keymaps/catpad/cats.h"
SIZE = 32


def load(path):
    rows = [r.rstrip("\n") for r in path.read_text().splitlines() if r.strip()]
    if len(rows) != SIZE or any(len(r) != SIZE for r in rows):
        raise SystemExit(f"{path.name}: tiene que ser de {SIZE}x{SIZE}")
    if any(c not in "#." for r in rows for c in r):
        raise SystemExit(f"{path.name}: solo se permiten '#' y '.'")
    return rows


def to_pages(rows):
    data = []
    for page in range(SIZE // 8):
        for x in range(SIZE):
            byte = 0
            for bit in range(8):
                if rows[page * 8 + bit][x] == "#":
                    byte |= 1 << bit
            data.append(byte)
    return data


def main():
    files = sorted(ART.glob("*.txt"))
    lines = [
        "// GENERADO por tools/gen_cats.py a partir de art/*.txt. No editar a mano.",
        "#pragma once",
        "#include <progmem.h>",
        "",
        f"#define CAT_W {SIZE}",
        f"#define CAT_H {SIZE}",
        "",
    ]
    for f in files:
        data = to_pages(load(f))
        lines.append(f"static const char PROGMEM cat_{f.stem}[{len(data)}] = {{")
        for i in range(0, len(data), 16):
            lines.append("    " + ", ".join(f"0x{b:02X}" for b in data[i:i + 16]) + ",")
        lines.append("};")
        lines.append("")
    OUT.write_text("\n".join(lines))
    print(f"{OUT.relative_to(ROOT)}: {len(files)} dibujos")


if __name__ == "__main__":
    main()
