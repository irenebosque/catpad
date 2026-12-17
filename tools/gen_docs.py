#!/usr/bin/env python3
"""Genera las imagenes del README (docs/*.svg) a partir de art/*.txt.

- docs/banner.svg        los gatos en fila, en plan logo
- docs/capa-<nombre>.svg el pad dibujado con lo que hace cada tecla y rueda

Si cambias las teclas en keymap.c, cambia tambien LAYERS aqui y vuelve a
ejecutar:  python3 tools/gen_docs.py
"""
from pathlib import Path
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
DOCS = ROOT / "docs"

BG = "#0d1117"
PANEL = "#161b22"
KEY = "#21262d"
KEY_EMPTY = "#161b22"
EDGE = "#30363d"
TEXT = "#e6edf3"
MUTED = "#8b949e"
OLED = "#7ee8fa"  # el azul-blanco de la pantalla
ACCENT = "#f778ba"
FONT = "ui-monospace, SFMono-Regular, Menlo, Consolas, monospace"


def load(name):
    return [r for r in (ART / f"{name}.txt").read_text().splitlines() if r.strip()]


def cat_rects(rows, x0, y0, px, color=OLED):
    out = []
    for y, row in enumerate(rows):
        x = 0
        while x < len(row):
            if row[x] == "#":
                start = x
                while x < len(row) and row[x] == "#":
                    x += 1
                out.append(
                    f'<rect x="{x0 + start * px}" y="{y0 + y * px}" width="{(x - start) * px}" height="{px}" fill="{color}"/>'
                )
            else:
                x += 1
    return "\n".join(out)


def text(x, y, s, size=14, color=TEXT, weight="normal", anchor="middle"):
    return (
        f'<text x="{x}" y="{y}" font-family="{FONT}" font-size="{size}" fill="{color}" '
        f'font-weight="{weight}" text-anchor="{anchor}">{escape(s)}</text>'
    )


def banner():
    cats = ["atajos_1", "musica_1", "numeros", "dormido", "cool"]
    px, size, gap = 5, 32 * 5, 36
    w = len(cats) * size + (len(cats) - 1) * gap + 80
    h = size + 110
    parts = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
             f'<rect width="{w}" height="{h}" rx="18" fill="{BG}"/>']
    for i, c in enumerate(cats):
        parts.append(cat_rects(load(c), 40 + i * (size + gap), 30, px))
    parts.append(text(w / 2, size + 62, "catpad", 34, TEXT, "bold"))
    parts.append(text(w / 2, size + 88, "un macro pad con un gato dentro", 15, MUTED))
    parts.append("</svg>")
    return "\n".join(parts)


# (titulo, detalle) por tecla, fila a fila. None = tecla sin uso.
# Ruedas: (girar izquierda, girar derecha) para arriba, medio y abajo.
LAYERS = {
    "atajos": {
        "titulo": "Capa ATAJOS", "cat": "atajos_1", "idx": 0,
        "keys": [
            [("Bloquear", "Win+L"), ("Explorador", "Win+E"), ("Ejecutar", "Win+R")],
            [("Portapapeles", "Win+V"), ("Captura", "Win+Shift+S"), ("Admin. tareas", "Ctrl+Shift+Esc")],
            [("Escritorio", "Win+D"), ("Vista tareas", "Win+Tab"), ("Nuevo escrit.", "Win+Ctrl+D")],
            [("YouTube", "abre la web"), ("GitHub", "abre la web"), ("Gmail", "abre la web")],
        ],
        "enc": [("Escritorio ant.", "Escritorio sig."), ("Ventana ant.", "Ventana sig."), ("Volumen -", "Volumen +")],
    },
    "musica": {
        "titulo": "Capa MUSICA", "cat": "musica_1", "idx": 1,
        "keys": [
            [("Anterior", "pista"), ("Play/Pausa", ""), ("Siguiente", "pista")],
            [("Silencio", "mute"), ("Luz: un color", "todas iguales"), ("Luz: arcoiris", "cada una distinta")],
            [None, None, None],
            [("Efecto ant.", "luces"), ("Luces", "on / off"), ("Efecto sig.", "luces")],
        ],
        "enc": [("Color luz -", "Color luz +"), ("Brillo luz -", "Brillo luz +"), ("Volumen -", "Volumen +")],
    },
    "numeros": {
        "titulo": "Capa NUMEROS", "cat": "numeros", "idx": 2,
        "keys": [
            [("7", ""), ("8", ""), ("9", "")],
            [("4", ""), ("5", ""), ("6", "")],
            [("1", ""), ("2", ""), ("3", "")],
            [("0", ""), (".", ""), ("Enter", "")],
        ],
        "enc": [("Flecha arriba", "Flecha abajo"), ("Re Pag", "Av Pag"), ("Volumen -", "Volumen +")],
    },
    "extra": {
        "titulo": "Capa EXTRA (vacia, para ti)", "cat": "dormido", "idx": 3,
        "keys": [[None] * 3 for _ in range(4)],
        "enc": [("", ""), ("", ""), ("Volumen -", "Volumen +")],
    },
}
GOTO = ["ATAJOS", "MUSICA", "NUMEROS"]


def layer_svg(layer):
    kw, kh, gap = 132, 74, 10
    left, top = 30, 124
    grid_w = 3 * kw + 2 * gap
    grid_h = 4 * kh + 3 * gap
    enc_cx = left + grid_w + 70
    w, h = enc_cx + 370, top + grid_h + 40
    p = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
         f'<rect width="{w}" height="{h}" rx="18" fill="{BG}"/>']
    # cabecera: gatito como en la pantalla + titulo
    p.append(f'<rect x="{left}" y="18" width="{32 * 2 + 12}" height="{32 * 2 + 12}" rx="6" fill="#000"/>')
    p.append(cat_rects(load(layer["cat"]), left + 6, 24, 2))
    p.append(text(left + 92, 50, layer["titulo"], 22, TEXT, "bold", "start"))
    p.append(text(left + 92, 74, "pulsar una rueda = cambiar de capa  |  girar = lo que pone al lado",
                  12, MUTED, anchor="start"))
    # placa
    p.append(f'<rect x="{left - 14}" y="{top - 14}" width="{enc_cx - left + 70}" height="{grid_h + 28}" '
             f'rx="16" fill="{PANEL}" stroke="{EDGE}"/>')
    for r, row in enumerate(layer["keys"]):
        for c, k in enumerate(row):
            x, y = left + c * (kw + gap), top + r * (kh + gap)
            fill = KEY if k else KEY_EMPTY
            p.append(f'<rect x="{x}" y="{y}" width="{kw}" height="{kh}" rx="10" fill="{fill}" stroke="{EDGE}"/>')
            if k:
                title, sub = k
                big = len(title) <= 2
                p.append(text(x + kw / 2, y + (kh / 2 + 10 if big else 32), title, 28 if big else 15, TEXT, "bold"))
                if sub:
                    p.append(text(x + kw / 2, y + 54, sub, 12, MUTED))
            else:
                p.append(text(x + kw / 2, y + kh / 2 + 5, "-", 14, EDGE))
    # ruedas: arriba (y fila 0), medio (fila 1.5), abajo (fila 3)
    for i, ry in enumerate([0, 1.5, 3]):
        cy = top + ry * (kh + gap) + kh / 2
        active = i == layer["idx"]
        p.append(f'<circle cx="{enc_cx}" cy="{cy}" r="30" fill="{KEY}" stroke="{ACCENT if active else EDGE}" stroke-width="{3 if active else 1}"/>')
        p.append(f'<circle cx="{enc_cx}" cy="{cy}" r="18" fill="none" stroke="{EDGE}"/>')
        p.append(f'<line x1="{enc_cx}" y1="{cy - 18}" x2="{enc_cx}" y2="{cy - 8}" stroke="{MUTED}" stroke-width="2"/>')
        tx = enc_cx + 48
        ccw, cw = layer["enc"][i]
        p.append(text(tx, cy - 14, f"pulsar: ir a {GOTO[i]}", 13, ACCENT if active else TEXT, "bold", "start"))
        if ccw or cw:
            p.append(text(tx, cy + 6, f"girar izq: {ccw}", 13, MUTED, anchor="start"))
            p.append(text(tx, cy + 24, f"girar der: {cw}", 13, MUTED, anchor="start"))
        else:
            p.append(text(tx, cy + 6, "girar: libre", 13, MUTED, anchor="start"))
    p.append("</svg>")
    return "\n".join(p)


def main():
    DOCS.mkdir(exist_ok=True)
    (DOCS / "banner.svg").write_text(banner())
    for name, layer in LAYERS.items():
        (DOCS / f"capa-{name}.svg").write_text(layer_svg(layer))
    print("docs/: banner.svg + " + ", ".join(f"capa-{n}.svg" for n in LAYERS))


if __name__ == "__main__":
    main()
