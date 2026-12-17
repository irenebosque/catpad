// Copyright 2026 catpad. SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* Pantalla */
#define OLED_TIMEOUT 300000 // se apaga tras 5 min sin uso (evita que se queme)
#define OLED_UPDATE_INTERVAL 50

/* Capas: 4 (Atajos, Musica, Numeros, Extra) */
#define DYNAMIC_KEYMAP_LAYER_COUNT 4
#define LAYER_STATE_8BIT

/* Efectos de luces disponibles (cada uno ocupa memoria) */
#define RGBLIGHT_EFFECT_BREATHING
#define RGBLIGHT_EFFECT_RAINBOW_MOOD
#define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#define RGBLIGHT_EFFECT_STATIC_GRADIENT
#define RGBLIGHT_EFFECT_TWINKLE

/* Bootmagic: tecla de arriba a la izquierda (fila 0, columna 0 de la matriz) */
#define BOOTMAGIC_ROW 0
#define BOOTMAGIC_COLUMN 0

/* Al estrenar (o borrar la memoria): arcoiris en movimiento, cada LED de un color */
#define RGBLIGHT_DEFAULT_MODE (RGBLIGHT_MODE_RAINBOW_SWIRL + 2)
