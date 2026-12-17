/* Copyright 2019-2020 DMQ Design
 * Modificado en 2026 para catpad: capas, ruedas, pantalla con gato y CatBIOS.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include QMK_KEYBOARD_H
#include "sendstring_spanish.h" // SEND_STRING escribe bien con el teclado en espanol
#include "cats.h"

/* ------------------------------------------------------------------ */
/* Capas                                                               */
/* ------------------------------------------------------------------ */
enum layers {
    _ATAJOS,  // pulsar rueda de arriba
    _MUSICA,  // pulsar rueda del medio
    _NUMEROS, // pulsar rueda de abajo
    _EXTRA,   // vacia, para lo que quieras (VIA la puede editar)
};

/* Teclas propias. En VIA aparecen como CUSTOM(0), CUSTOM(1)... */
enum custom_keycodes {
    CK_YOUTUBE = QK_KB_0,
    CK_GITHUB,
    CK_GMAIL,
    CK_WIN_NEXT, // como Alt+Tab, pero girando la rueda
    CK_WIN_PREV, // como Alt+Shift+Tab
    CK_LUZ_UNA,  // luces: las tres del mismo color
    CK_LUZ_ARCO, // luces: cada una de un color (arcoiris)
};

/* Atajos de Windows con nombre legible */
#define W_LOCK  LGUI(KC_L)          // bloquear
#define W_EXPL  LGUI(KC_E)          // explorador de archivos
#define W_RUN   LGUI(KC_R)          // ejecutar
#define W_CLIP  LGUI(KC_V)          // historial del portapapeles
#define W_SNIP  LSG(KC_S)           // captura de pantalla (Win+Shift+S)
#define W_TASK  LCTL(LSFT(KC_ESC))  // administrador de tareas
#define W_DESK  LGUI(KC_D)          // mostrar escritorio
#define W_VIEW  LGUI(KC_TAB)        // vista de tareas
#define W_NEWD  LCTL(LGUI(KC_D))    // nuevo escritorio virtual
#define W_DLEFT LCTL(LGUI(KC_LEFT)) // escritorio virtual anterior
#define W_DRGHT LCTL(LGUI(KC_RGHT)) // escritorio virtual siguiente

/* Pulsar una rueda cambia de capa. Igual en todas las capas. */
#define ENC_TOP TO(_ATAJOS)
#define ENC_MID TO(_MUSICA)
#define ENC_BOT TO(_NUMEROS)

// clang-format off
/* LAYOUT: fila a fila; la 4a tecla de las filas 1-3 es pulsar la rueda de esa altura.
 *   [ ][ ][ ]  (rueda arriba)
 *   [ ][ ][ ]  (rueda medio)
 *   [ ][ ][ ]  (rueda abajo)
 *   [ ][ ][ ]
 */
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_ATAJOS] = LAYOUT(
        W_LOCK,     W_EXPL,    W_RUN,     ENC_TOP,
        W_CLIP,     W_SNIP,    W_TASK,    ENC_MID,
        W_DESK,     W_VIEW,    W_NEWD,    ENC_BOT,
        CK_YOUTUBE, CK_GITHUB, CK_GMAIL
    ),
    [_MUSICA] = LAYOUT(
        KC_MPRV,    KC_MPLY,   KC_MNXT,   ENC_TOP,
        KC_MUTE,    CK_LUZ_UNA, CK_LUZ_ARCO, ENC_MID,  // luces: todas de un color / cada una distinta
        KC_NO,      KC_NO,     KC_NO,     ENC_BOT,
        UG_PREV,    UG_TOGG,   UG_NEXT
    ),
    [_NUMEROS] = LAYOUT(
        KC_7,       KC_8,      KC_9,      ENC_TOP,
        KC_4,       KC_5,      KC_6,      ENC_MID,
        KC_1,       KC_2,      KC_3,      ENC_BOT,
        KC_0,       KC_DOT,    KC_ENT
    ),
    [_EXTRA] = LAYOUT(
        KC_NO,      KC_NO,     KC_NO,     ENC_TOP,
        KC_NO,      KC_NO,     KC_NO,     ENC_MID,
        KC_NO,      KC_NO,     KC_NO,     ENC_BOT,
        KC_NO,      KC_NO,     KC_NO
    ),
};

/* Girar las ruedas: { rueda arriba, rueda medio, rueda abajo }
 * ENCODER_CCW_CW(izquierda, derecha). Tambien se puede cambiar desde VIA. */
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_ATAJOS]  = { ENCODER_CCW_CW(W_DLEFT, W_DRGHT), ENCODER_CCW_CW(CK_WIN_PREV, CK_WIN_NEXT), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_MUSICA]  = { ENCODER_CCW_CW(UG_HUED, UG_HUEU), ENCODER_CCW_CW(UG_VALD, UG_VALU),         ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_NUMEROS] = { ENCODER_CCW_CW(KC_UP,   KC_DOWN), ENCODER_CCW_CW(KC_PGUP, KC_PGDN),         ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_EXTRA]   = { ENCODER_CCW_CW(KC_NO,   KC_NO),   ENCODER_CCW_CW(KC_NO,   KC_NO),           ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
};
// clang-format on

/* ------------------------------------------------------------------ */
/* Estado                                                              */
/* ------------------------------------------------------------------ */
#define WIN_SWITCH_HOLD_MS 900   // cuanto se mantiene Alt tras girar la rueda
#define EGG_SHOW_MS        5000  // cuanto dura el easter egg en pantalla
#define SLEEP_AFTER_MS     30000 // gato dormido tras 30 s sin tocar nada
                                 // (la pantalla se apaga con OLED_TIMEOUT, config.h)

static bool     win_switch_active = false;
static uint16_t win_switch_timer  = 0;

static uint8_t  enc_buttons_down = 0; // bit por rueda pulsada (para el easter egg)
static bool     egg_active       = false;
static uint32_t egg_timer        = 0;

static uint32_t boot_count = 0;

static bool     rgb_msg_active = false; // mostrar el efecto de luces un momento al cambiarlo
static uint32_t rgb_msg_timer  = 0;

static void win_switch_release(void) {
    if (win_switch_active) {
        unregister_code(KC_LALT);
        win_switch_active = false;
    }
}

/* Abre una web en el navegador predeterminado: Win+R, direccion, Enter */
static void open_url_P(const char *url) {
    tap_code16(LGUI(KC_R));
    wait_ms(400); // dar tiempo a que se abra la ventana Ejecutar
    send_string_P(url);
    tap_code(KC_ENT);
}

void keyboard_post_init_user(void) {
    boot_count = eeconfig_read_user() + 1; // para que CatBIOS cambie de frases
    eeconfig_update_user(boot_count);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    /* Easter egg: las tres ruedas pulsadas a la vez. Se detecta por posicion
     * fisica (columna 4 de la matriz), asi funciona aunque se cambien en VIA. */
    if (IS_KEYEVENT(record->event) && record->event.key.col == 4 && record->event.key.row < 3) {
        uint8_t bit = 1 << record->event.key.row;
        if (record->event.pressed) {
            enc_buttons_down |= bit;
            if (enc_buttons_down == 0x07) {
                egg_active = true;
                egg_timer  = timer_read32();
            }
        } else {
            enc_buttons_down &= ~bit;
        }
    }

    /* Cualquier otra tecla suelta el Alt de "cambiar de ventana" */
    if (keycode != CK_WIN_NEXT && keycode != CK_WIN_PREV && record->event.pressed) {
        win_switch_release();
    }

    if (!record->event.pressed) {
        return true;
    }
    if (IS_UNDERGLOW_KEYCODE(keycode) || keycode == CK_LUZ_UNA || keycode == CK_LUZ_ARCO) {
        rgb_msg_active = true;
        rgb_msg_timer  = timer_read32();
    }
    switch (keycode) {
        case CK_YOUTUBE:
            open_url_P(PSTR("https://www.youtube.com"));
            return false;
        case CK_GITHUB:
            open_url_P(PSTR("https://github.com"));
            return false;
        case CK_GMAIL:
            open_url_P(PSTR("https://mail.google.com"));
            return false;
        case CK_LUZ_UNA:
            rgblight_enable();
            rgblight_mode(RGBLIGHT_MODE_STATIC_LIGHT);
            return false;
        case CK_LUZ_ARCO:
            rgblight_enable();
            rgblight_mode(RGBLIGHT_MODE_RAINBOW_SWIRL + 2);
            return false;
        case CK_WIN_NEXT:
        case CK_WIN_PREV:
            if (!win_switch_active) {
                register_code(KC_LALT);
                win_switch_active = true;
            }
            win_switch_timer = timer_read();
            tap_code16(keycode == CK_WIN_NEXT ? KC_TAB : LSFT(KC_TAB));
            return false;
    }
    return true;
}

void housekeeping_task_user(void) {
    if (win_switch_active && timer_elapsed(win_switch_timer) > WIN_SWITCH_HOLD_MS) {
        win_switch_release();
    }
}

/* ------------------------------------------------------------------ */
/* Pantalla                                                            */
/* ------------------------------------------------------------------ */
#ifdef OLED_ENABLE

#    define TXT_COL  6  // el texto empieza a la derecha del gato (32 px + margen)
#    define TXT_W    (OLED_DISPLAY_WIDTH / OLED_FONT_WIDTH - TXT_COL)
#    define FULL_W   (OLED_DISPLAY_WIDTH / OLED_FONT_WIDTH)

/* --- CatBIOS: frases de arranque (max 21 caracteres, sin acentos) --- */
static const char p00[] PROGMEM = "Calentando el cafe";
static const char p01[] PROGMEM = "Alimentando al gato";
static const char p02[] PROGMEM = "Reticulando bigotes";
static const char p03[] PROGMEM = "Compilando ronroneos";
static const char p04[] PROGMEM = "Desenredando ovillos";
static const char p05[] PROGMEM = "Tirando cosas de mesa";
static const char p06[] PROGMEM = "Calibrando la siesta";
static const char p07[] PROGMEM = "Entrando en la caja";
static const char p08[] PROGMEM = "Ajustando bigotes...";
static const char p09[] PROGMEM = "Saliendo de vim...";
static const char p10[] PROGMEM = "Centrando un div...";
static const char p11[] PROGMEM = "Buscando el ; perdido";
static const char p12[] PROGMEM = "Culpando a la cache";
static const char p13[] PROGMEM = "Ignorando warnings";
static const char p14[] PROGMEM = "Borrando node_modules";
static const char p15[] PROGMEM = "Sobornando al linter";
static const char p16[] PROGMEM = "Haciendo git blame";
static const char p17[] PROGMEM = "Persiguiendo punteros";
static const char p18[] PROGMEM = "Dividiendo entre 0";
static const char p19[] PROGMEM = "Funciona en mi PC (?)";
static const char p20[] PROGMEM = "Reiniciando el router";
static const char p21[] PROGMEM = "Contando hasta 0xFF";
static const char p22[] PROGMEM = "El gato esta bien";

static const char *const boot_phrases[] PROGMEM = {
    p00, p01, p02, p03, p04, p05, p06, p07, p08, p09, p10, p11,
    p12, p13, p14, p15, p16, p17, p18, p19, p20, p21, p22,
};
#    define N_PHRASES   (sizeof(boot_phrases) / sizeof(boot_phrases[0]))
#    define BOOT_SHOWN  3    // frases por arranque
#    define BOOT_STEPMS 1300 // cada cuanto cambia la frase
#    define BOOT_DONEMS 800  // cuanto se ve "Listo! Miau."
#    define BOOT_MS     (BOOT_SHOWN * BOOT_STEPMS + BOOT_DONEMS)

static uint8_t boot_pick[BOOT_SHOWN];

/* Elige BOOT_SHOWN frases distintas a partir del contador de arranques */
static void pick_boot_phrases(void) {
    uint32_t x = boot_count * 2654435761u + 0x9E3779B9u;
    for (uint8_t i = 0; i < BOOT_SHOWN; i++) {
        bool repeated;
        do {
            x ^= x << 13;
            x ^= x >> 17;
            x ^= x << 5;
            boot_pick[i] = x % N_PHRASES;
            repeated     = false;
            for (uint8_t j = 0; j < i; j++) repeated |= boot_pick[j] == boot_pick[i];
        } while (repeated);
    }
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    pick_boot_phrases();
    return OLED_ROTATION_180; // la pantalla va montada al reves en el SPIN
}

/* Escribe texto de PROGMEM en una linea, rellenando con espacios */
static void line_P(uint8_t col, uint8_t line, uint8_t width, const char *s) {
    oled_set_cursor(col, line);
    uint8_t n = 0;
    char    c;
    while (s && n < width && (c = pgm_read_byte(s++))) {
        oled_write_char(c, false);
        n++;
    }
    while (n++ < width) oled_write_char(' ', false);
}
#    define TXT(line, str) line_P(TXT_COL, line, TXT_W, PSTR(str))

static void draw_cat(const char *bmp) {
    for (uint8_t i = 0; i < CAT_W * CAT_H / 8; i++) {
        oled_write_raw_byte(pgm_read_byte(bmp + i), (i / CAT_W) * OLED_DISPLAY_WIDTH + (i % CAT_W));
    }
}

/* Barra de progreso dibujada en pixeles en la linea 1 */
static void draw_bar(uint8_t percent) {
    const uint8_t x0 = 2, x1 = OLED_DISPLAY_WIDTH - 3;
    uint8_t       fill = x0 + (uint16_t)(x1 - x0) * percent / 100;
    for (uint8_t x = x0; x <= x1; x++) {
        uint8_t b = (x == x0 || x == x1) ? 0x7E : (x <= fill ? 0x7E : 0x42);
        oled_write_raw_byte(b, OLED_DISPLAY_WIDTH + x);
    }
}

static void render_boot(uint32_t t) {
    line_P(0, 0, FULL_W, PSTR("CatBIOS v1.0"));
    uint8_t step = t / BOOT_STEPMS;
    if (step < BOOT_SHOWN) {
        draw_bar(t * 100 / (BOOT_SHOWN * BOOT_STEPMS));
        line_P(0, 2, FULL_W, (const char *)pgm_read_ptr(&boot_phrases[boot_pick[step]]));
        line_P(0, 3, FULL_W, PSTR(""));
    } else {
        draw_bar(100);
        line_P(0, 2, FULL_W, PSTR(""));
        line_P(0, 3, FULL_W, PSTR("Listo! Miau."));
    }
}

/* Nombre corto del efecto de luces actual (max 10 caracteres) */
static const char *rgb_effect_name(void) {
    if (!rgblight_is_enabled()) return PSTR("Apagadas");
    uint8_t m = rgblight_get_mode();
    if (m >= RGBLIGHT_MODE_TWINKLE) return PSTR("Destellos");
    if (m >= RGBLIGHT_MODE_STATIC_GRADIENT) return PSTR("Degradado");
    if (m >= RGBLIGHT_MODE_RAINBOW_SWIRL) return PSTR("Arcoiris");
    if (m >= RGBLIGHT_MODE_RAINBOW_MOOD) return PSTR("Cambiante");
    if (m >= RGBLIGHT_MODE_BREATHING) return PSTR("Respira");
    return PSTR("Un color");
}

static void render_layer(uint8_t layer, uint32_t now) {
    bool frame = (now / 500) & 1; // animaciones de 2 fotogramas
    switch (layer) {
        case _ATAJOS:
            draw_cat(frame ? cat_atajos_2 : cat_atajos_1); // el "_" parpadea
            TXT(0, "ATAJOS");
            TXT(1, "1 Escritorios");
            TXT(2, "2 Ventanas");
            TXT(3, "3 Volumen");
            break;
        case _MUSICA:
            draw_cat(frame ? cat_musica_2 : cat_musica_1); // mueve la cabeza
            TXT(0, "MUSICA");
            TXT(1, "1 Color luces");
            TXT(2, "2 Brillo luces");
            if (rgb_msg_active && timer_elapsed32(rgb_msg_timer) < 2500) {
                oled_set_cursor(TXT_COL, 3);
                oled_write_P(PSTR("Luz: "), false);
                line_P(TXT_COL + 5, 3, TXT_W - 5, rgb_effect_name());
            } else {
                rgb_msg_active = false;
                TXT(3, "3 Volumen");
            }
            break;
        case _NUMEROS:
            draw_cat(cat_numeros);
            TXT(0, "NUMEROS  2+2=5");
            TXT(1, "1 Arriba/abajo");
            TXT(2, "2 Re/Av Pagina");
            TXT(3, "3 Volumen");
            break;
        default:
            draw_cat(cat_dormido);
            TXT(0, "CAPA EXTRA");
            TXT(1, "(vacia)");
            TXT(2, "");
            TXT(3, "3 Volumen");
            break;
    }
}

static void render_sleep(uint32_t now) {
    draw_cat(cat_dormido);
    /* zzZ que suben: 4 posiciones que se repiten */
    static const uint8_t zcol[] PROGMEM = {14, 16, 18, 17};
    uint8_t              step = (now / 700) % 4;
    for (uint8_t line = 0; line < 4; line++) {
        TXT(line, "");
    }
    oled_set_cursor(pgm_read_byte(&zcol[step]), 3 - step);
    oled_write_P(step == 3 ? PSTR("Z") : PSTR("z"), false);
}

static void render_egg(void) {
    draw_cat(cat_cool);
    TXT(0, "");
    TXT(1, "  MAXIME");
    TXT(2, "      ROCKS");
    TXT(3, "");
}

enum screen { SCR_NONE, SCR_BOOT, SCR_LAYER, SCR_SLEEP, SCR_EGG };

bool oled_task_user(void) {
    static uint8_t last_screen = SCR_NONE, last_layer = 0xFF;
    uint32_t       now   = timer_read32();
    uint8_t        layer = get_highest_layer(layer_state);
    uint8_t        screen;

    if (egg_active && timer_elapsed32(egg_timer) > EGG_SHOW_MS) egg_active = false;

    if (egg_active) {
        screen = SCR_EGG;
    } else if (now < BOOT_MS) {
        screen = SCR_BOOT;
    } else if (last_input_activity_elapsed() > SLEEP_AFTER_MS) {
        screen = SCR_SLEEP;
    } else {
        screen = SCR_LAYER;
    }

    /* Al cambiar de pantalla se borra todo una vez (no en cada fotograma, para no parpadear) */
    if (screen != last_screen || (screen == SCR_LAYER && layer != last_layer)) {
        oled_clear();
        last_screen = screen;
        last_layer  = layer;
    }

    switch (screen) {
        case SCR_BOOT:  render_boot(now); break;
        case SCR_SLEEP: render_sleep(now); break;
        case SCR_EGG:   render_egg(); break;
        default:        render_layer(layer, now); break;
    }
    return false;
}
#endif
