<p align="center">
  <img src="docs/banner.svg" alt="Los gatos de catpad: tecleando, con cascos, con gafas, dormido y con gafas de sol" width="100%">
</p>

<p align="center">
  <b>Un macro pad de 12 teclas, 3 ruedas y una pantallita donde vive un gato.</b><br>
  Firmware QMK hecho a medida. Regalo de amigo invisible 🎁
</p>

---

## Índice

1. [¿Qué es esto?](#qué-es-esto)
2. [⚠️ Antes de nada: el cable](#️-antes-de-nada-el-cable)
3. [Cómo se usa](#cómo-se-usa)
4. [La configuración actual, capa a capa](#la-configuración-actual-capa-a-capa)
5. [Windows, Mac y Linux](#windows-mac-y-linux)
6. [¿Qué es QMK? ¿Y VIA?](#qué-es-qmk-y-via)
7. [Cambiarlo a tu gusto](#cambiarlo-a-tu-gusto)
8. [Virguerías que se le podrían programar](#virguerías-que-se-le-podrían-programar)
9. [Qué hay en este repositorio](#qué-hay-en-este-repositorio)
10. [Créditos y licencia](#créditos-y-licencia)

---

## ¿Qué es esto?

Un **macro pad** es un teclado pequeñito de teclas "sueltas" que no escriben letras, sino que hacen **lo que tú quieras**: lanzar atajos, abrir programas, controlar la música, escribir textos enteros, cambiar de escritorio, silenciar el micro en una reunión… Lo típico de streamers, editores de vídeo y gente que vive pegada al teclado.

Este en concreto es un **SPIN de DMQ Design**:

| | |
|---|---|
| **Teclas** | 12, mecánicas e intercambiables (hot-swap) |
| **Ruedas** | 3 *encoders* que se pueden **girar** y **pulsar** |
| **Pantalla** | OLED de 128×32 píxeles |
| **Luces** | 3 LEDs RGB |
| **Cerebro** | ATmega32U4 (32 KB de memoria, de los que el firmware usa el ~86%) |
| **Firmware** | [QMK](https://qmk.fm), de código abierto |

> [!TIP]
> **Lo que viene configurado es solo un ejemplo.** Cada tecla y cada rueda puede hacer **lo que tú quieras**. Por ejemplo:
>
> - 🚀 **Hacer un `git push`** de un solo toque (o `git add`, `commit` y `push` del tirón).
> - 🧰 **Abrir el programa que más usas**: VS Code, Spotify, Photoshop, la terminal, Discord…
> - ✍️ **Escribir textos que repites mucho**: tu email, una firma, un comando largo.
> - 🎙️ **Silenciar el micro** en las reuniones, cambiar de escena en OBS, *push-to-talk* en Discord…
>
> Teclas, ruedas, pantalla, luces e incluso el gato: todo está pensado para que lo cambies. Ver [Cambiarlo a tu gusto](#cambiarlo-a-tu-gusto) y [Virguerías](#virguerías-que-se-le-podrían-programar).

---

## ⚠️ Antes de nada: el cable

> [!IMPORTANT]
> **Hace falta un cable USB-C de DATOS, no uno de solo carga.**
> Muchos cables USB-C que vienen con auriculares, lámparas, etc. solo llevan corriente. Con uno de esos **la pantalla y las luces se encienden, pero el ordenador no ve ningún teclado** y parece que no funciona. Si te pasa, prueba con otro cable (el del móvil suele valer).

No necesita drivers ni instalar nada: el ordenador lo reconoce como un teclado normal.

---

## Cómo se usa

### Las capas

El pad tiene varias **capas**: es como si tuviera varios teclados distintos guardados y fueras cambiando de uno a otro. **Pulsa una rueda** para ir a su capa:

| Rueda | Al pulsarla vas a… | El gato de la pantalla |
|---|---|---|
| ⬆️ **Arriba** | **ATAJOS**: atajos de Windows y webs | tecleando en un portátil |
| ⏺️ **Medio** | **MÚSICA**: multimedia y luces | con cascos, moviendo la cabeza |
| ⬇️ **Abajo** | **NÚMEROS**: teclado numérico | empollón con gafas |

Te quedas en esa capa hasta que pulses otra rueda. La pantalla siempre dice dónde estás y qué hace cada rueda al **girarla**.

### La pantalla

- **CatBIOS**: al conectarlo, el pad "arranca" como un PC antiguo, con una barra de progreso y frases absurdas al estilo de las pantallas de carga de los videojuegos de los 2000. Salen 3 al azar cada vez, de una lista de 23 (`Saliendo de vim...`, `Culpando a la cache`, `Compilando ronroneos`…). Las teclas funcionan desde el primer momento, no hay que esperar.
- **Gato por capa**: cada capa tiene su gato, algunos animados.
- **Siesta**: tras 30 segundos sin tocar nada, el gato se duerme (`zzZ`). A los 5 minutos la pantalla se apaga para que no se queme. Cualquier tecla la despierta.
- **Luces**: al cambiar algo de las luces, la pantalla dice unos segundos qué efecto hay puesto.

> 🥚 **Hay un easter egg escondido.** Pista: las ruedas no solo sirven para girar. (Si lees `keymap.c` te lo vas a destripar, avisado quedas.)

---

## La configuración actual, capa a capa

Así viene de fábrica, como **punto de partida**: si alguna tecla no te sirve, cámbiala por lo que de verdad uses (ver [ejemplos](#ejemplos-de-cosas-que-puedes-configurar)).

La rueda marcada en rosa es la de la capa en la que estás.

### ⬆️ Capa ATAJOS (la principal)

<img src="docs/capa-atajos.svg" alt="Capa ATAJOS: Bloquear, Explorador, Ejecutar / Portapapeles, Captura, Administrador de tareas / Escritorio, Vista de tareas, Nuevo escritorio / YouTube, GitHub, Gmail" width="100%">

| Tecla | Hace | Atajo |
|---|---|---|
| 🔒 Bloquear | Bloquea el PC | `Win + L` |
| 📁 Explorador | Abre el explorador de archivos | `Win + E` |
| ▶️ Ejecutar | Abre "Ejecutar" | `Win + R` |
| 📋 Portapapeles | **Historial** del portapapeles (todo lo que has copiado) | `Win + V` |
| ✂️ Captura | Captura de una zona de la pantalla | `Win + Shift + S` |
| 📊 Admin. tareas | Administrador de tareas | `Ctrl + Shift + Esc` |
| 🖥️ Escritorio | Minimiza todo / lo restaura | `Win + D` |
| 🗂️ Vista tareas | Todas las ventanas y escritorios | `Win + Tab` |
| ➕ Nuevo escritorio | Crea un escritorio virtual | `Win + Ctrl + D` |
| ▶️ YouTube · 🐙 GitHub · ✉️ Gmail | Abre la web en el navegador predeterminado | `Win + R` → URL → `Enter` |

| Rueda | Girar ⟲ / ⟳ |
|---|---|
| ⬆️ Arriba | Escritorio virtual anterior / siguiente (`Win + Ctrl + ← / →`) |
| ⏺️ Medio | Cambiar de ventana, como `Alt + Tab` pero girando |
| ⬇️ Abajo | Volumen − / + |

### ⏺️ Capa MÚSICA

<img src="docs/capa-musica.svg" alt="Capa MÚSICA: Anterior, Play/Pausa, Siguiente / Silencio, Luz un color, Luz arcoíris / libres / Efecto anterior, Luces on/off, Efecto siguiente" width="100%">

| Tecla | Hace |
|---|---|
| ⏮️ ⏯️ ⏭️ | Pista anterior, play/pausa, pista siguiente (Spotify, YouTube, lo que suene) |
| 🔇 Silencio | Mute |
| 💡 Luz: un color | Las tres luces fijas del mismo color (el color se elige con la rueda de arriba) |
| 🌈 Luz: arcoíris | Cada luz de un color, en movimiento |
| 💡 Efecto ← / → | Recorre los efectos: un color, respira, cambiante, arcoíris, degradado, destellos |
| 💡 Luces | Enciende / apaga las luces |
| *(fila 3)* | Libre, para lo que quieras |

| Rueda | Girar ⟲ / ⟳ |
|---|---|
| ⬆️ Arriba | Color de las luces |
| ⏺️ Medio | Brillo de las luces |
| ⬇️ Abajo | Volumen − / + |

Lo que ajustes de las luces se queda guardado aunque lo desconectes.

### ⬇️ Capa NÚMEROS

<img src="docs/capa-numeros.svg" alt="Capa NÚMEROS: 7 8 9 / 4 5 6 / 1 2 3 / 0 . Enter" width="100%">

Números normales (no los del teclado numérico), así funcionan igual tengas el Bloq Num como lo tengas.

| Rueda | Girar ⟲ / ⟳ |
|---|---|
| ⬆️ Arriba | Flecha arriba / abajo |
| ⏺️ Medio | Re Pág / Av Pág |
| ⬇️ Abajo | Volumen − / + |

### Capa EXTRA (vacía)

Hay una cuarta capa sin nada, esperando a que le des uso. Ahora mismo no hay ninguna tecla que lleve a ella: tendrás que ponerla tú (por ejemplo, desde VIA).

---

## Windows, Mac y Linux

El pad **funciona en cualquier ordenador** sin instalar nada, pero esta configuración está **pensada para Windows con el teclado en español**:

| | Windows | Mac | Linux |
|---|---|---|---|
| Cambiar de capa, pantalla, luces | ✅ | ✅ | ✅ |
| Multimedia, volumen, números | ✅ | ✅ | ✅ |
| Capa ATAJOS (`Win + …`) | ✅ | ❌ (`Win` es `Cmd` en Mac) | depende del escritorio |
| Abrir webs | ✅ con teclado **español** | ❌ | ❌ |

- **¿Por qué importa el idioma del teclado?** El pad no manda letras, manda "posiciones de tecla", y es el ordenador quien decide qué carácter es. En español `:` es `Shift + .` y `/` es `Shift + 7`; si Windows estuviera en inglés, `https://` saldría como `https>&&`. Si es tu caso, cambia `#include "sendstring_spanish.h"` en `keymap.c` (o quita esa línea para inglés).
- **En Mac**, la primera vez puede salir el "Asistente de configuración del teclado" pidiendo pulsar teclas que el pad no tiene. Ciérralo sin más.

---

## ¿Qué es QMK? ¿Y VIA?

**[QMK](https://qmk.fm)** (*Quantum Mechanical Keyboard*) es el firmware de código abierto que llevan miles de teclados mecánicos. Es C, se compila y se graba en el chip del teclado. Como es el teclado el que hace el trabajo, **no hace falta ningún programa en el ordenador**: todo funciona igual en cualquier PC.

**[VIA](https://usevia.app)** es una web que habla con el firmware QMK y te deja **cambiar teclas y ruedas al momento, sin compilar nada**. Los cambios se guardan en el propio pad.

Dicho de otra forma:

| Quiero… | Herramienta | Dificultad |
|---|---|---|
| Cambiar qué hace una tecla o una rueda | **VIA** | 🟢 2 minutos |
| Cambiar los gatos, la pantalla, CatBIOS, añadir lógica | **QMK** (editar el código y compilar) | 🟡 una tarde |
| Programar algo que hable con el PC (ver virguerías) | **QMK + un script en el PC** | 🔴 un finde |

---

## Cambiarlo a tu gusto

### Nivel 1: VIA, sin compilar

1. Abre **[usevia.app](https://usevia.app)** en Chrome o Edge (Firefox y Safari no tienen acceso USB).
2. Pulsa *Authorize device* y elige **SPIN**.
3. Si no lo reconoce: ve a *Settings* → activa *Show Design tab* → en *Design* carga [`catpad-via.json`](catpad-via.json). Ese fichero también le da nombre a las teclas propias (YouTube, Luz: arcoíris…), que si no salen como `CUSTOM(0)`, `CUSTOM(1)`…
4. Haz clic en una tecla y elige qué quieres que haga. Listo.

> [!WARNING]
> Entrar en modo grabación (ver abajo) **borra los cambios hechos con VIA** y vuelve a lo que diga el firmware. Si haces cambios en VIA que te gusten, pásalos también a `keymap.c`.

### Nivel 2: el código (QMK)

Este repo es un [*userspace* externo de QMK](https://docs.qmk.fm/newbs_external_userspace): solo contiene **tus** ficheros; el resto de QMK se descarga aparte.

**Instalar QMK** (una vez):

```bash
# macOS / Linux
python3 -m pip install --user qmk   # o en Mac: brew install qmk/qmk/qmk
qmk setup                           # descarga qmk_firmware y los compiladores

# Windows: instala "QMK MSYS" (https://msys.qmk.fm) y ejecuta qmk setup dentro
```

**Compilar este repo:**

```bash
git clone https://github.com/irenebosque/catpad.git
cd catpad
qmk config user.overlay_dir="$(pwd)"    # le dice a QMK dónde está tu keymap
qmk compile -kb dmqdesign/spin -km catpad
```

**Grabarlo en el pad:**

1. Desconecta el pad.
2. **Mantén pulsada la tecla de arriba a la izquierda y conéctalo.** La pantalla se queda apagada: está en modo grabación.
3. Ejecuta:
   ```bash
   qmk flash -kb dmqdesign/spin -km catpad
   ```
   Se reinicia solo cuando acaba.

**¿Sin compilar?** En [`firmware/catpad.hex`](firmware/catpad.hex) está el firmware ya compilado. Se puede grabar con [QMK Toolbox](https://github.com/qmk/qmk_toolbox) (Windows/Mac, con interfaz): abrir el `.hex`, poner el pad en modo grabación y darle a *Flash*.

> Es muy difícil "romperlo": el modo grabación vive en una zona del chip que no se borra al grabar. Si algo sale mal, se vuelve a entrar y se graba otra cosa.

### Dónde se cambia cada cosa

| Quiero cambiar… | Fichero |
|---|---|
| Qué hace cada tecla | `keymap.c` → `keymaps[]` |
| Qué hacen las ruedas al girar | `keymap.c` → `encoder_map[]` |
| Las webs que se abren | `keymap.c` → `CK_YOUTUBE`, `CK_GITHUB`, `CK_GMAIL` |
| Las frases de CatBIOS | `keymap.c` → `p00`…`p22` (máx. 21 caracteres, sin acentos) |
| Textos de la pantalla | `keymap.c` → `render_layer()` |
| Tiempos (siesta, apagado, CatBIOS) | `keymap.c` (`SLEEP_AFTER_MS`, `BOOT_*`) y `config.h` (`OLED_TIMEOUT`) |
| Efectos de luces disponibles | `config.h` → `RGBLIGHT_EFFECT_*` |
| Funciones activadas (VIA, ratón, MIDI…) | `rules.mk` |

### Dibujar tus propios gatos (o lo que quieras)

Los dibujos son **texto**: cuadrículas de 32×32 en [`art/`](art) donde `#` es un píxel encendido y `.` uno apagado. Edita uno (o crea otro), y luego:

```bash
python3 tools/gen_cats.py   # convierte art/*.txt en cats.h para la pantalla
python3 tools/gen_docs.py   # regenera las imágenes de este README
```

Para dibujar a mano en un editor de píxeles y pasarlo a QMK también va muy bien [image2cpp](https://javl.github.io/image2cpp/).

---

## Virguerías que se le podrían programar

### Ejemplos de cosas que puedes configurar

Las posibilidades son prácticamente infinitas; estas son solo unas ideas para empezar, y casi todas se hacen **desde VIA (pestaña *Macros*), sin compilar nada**:

| Idea | Cómo se hace |
|---|---|
| 🚀 **`git push` con una tecla** | Una macro que escribe `git push` + `Enter` en la terminal. O la versión completa: `git add -A && git commit -m "wip" && git push` |
| 🧰 **Abrir un programa que usas a menudo** | En Windows: macro `Win + R` → nombre del programa (`code`, `spotify`, `cmd`…) → `Enter`. En Mac: `Cmd + Espacio` → nombre → `Enter` |
| 🌐 **Abrir tus webs favoritas** | Igual que las teclas de YouTube, GitHub y Gmail, pero con las tuyas |
| ✍️ **Escribir textos repetidos** | Tu email, tu dirección, una firma, un saludo, un comando largo |
| ⌨️ **Atajos de tus programas** | Guardar, deshacer, exportar en Photoshop, comentar código en VS Code, cortar clip en el editor de vídeo… |
| 🎙️ **Reuniones y streaming** | Silenciar micro / cámara en Teams, Zoom o Meet, cambiar de escena en OBS, *push-to-talk* en Discord |
| 🎛️ **Ruedas a medida** | Zoom, scroll horizontal, deshacer/rehacer girando, mover la línea de tiempo en un editor de vídeo… |

Y si VIA se te queda corto, con el código de QMK se puede llegar mucho más lejos:

### Más allá: lo que permite QMK

Cosas que QMK permite y que este pad podría hacer, de más fácil a más loca:

- **Una tecla, dos funciones** (*tap-hold*): pulsar = una cosa, mantener = otra. Por ejemplo, el `0` que mantenido cambia de capa.
- **Tap dance**: una pulsación, doble pulsación y triple pulsación hacen cosas distintas.
- **Combos**: pulsar dos teclas a la vez dispara una tercera acción.
- **Macros de texto**: firmas de email, comandos que siempre escribes (`git status`, `docker compose up -d`…), plantillas de código.
- **Leader key**: pulsas una tecla "líder" y luego una secuencia, como en vim (`líder, g, s` → `git status`).
- **Teclas F13–F24**: no las usa ningún programa por defecto, así que son perfectas para asignarlas en VS Code, OBS, Discord (*push-to-talk*), AutoHotkey o PowerToys sin pisar ningún atajo.
- **Ratón**: mover el puntero y hacer scroll con las ruedas (*mouse keys*).
- **Controlador MIDI**: las ruedas como potenciómetros para música o para OBS.
- **Pomodoro o cronómetro** en la pantalla, con aviso por las luces.
- **Un minijuego** en la pantalla jugado con las ruedas (un Snake de 128×32 cabe).
- **Pantalla conectada al PC** (*Raw HID*): con un script pequeño en el ordenador, el pad puede mostrar la canción que suena, el uso de CPU, si tienes el micro silenciado en Teams, la hora, el tiempo… y las luces pueden ponerse rojas cuando falla la build de CI.
- **Capas automáticas** según la aplicación activa (también con un script en el PC): atajos de VS Code cuando estás en VS Code, de Photoshop en Photoshop…

Ideas y ejemplos: la [documentación de QMK](https://docs.qmk.fm) y la carpeta `keyboards/*/keymaps` del repositorio de QMK, con miles de keymaps de otra gente.

---

## Qué hay en este repositorio

```
catpad/
├── keyboards/dmqdesign/spin/keymaps/catpad/
│   ├── keymap.c        ← teclas, ruedas, pantalla, CatBIOS, todo
│   ├── config.h        ← ajustes (tiempos, efectos de luces)
│   ├── rules.mk        ← funciones de QMK activadas
│   └── cats.h          ← los gatos en bytes (generado, no tocar)
├── art/*.txt           ← los gatos en texto, para editarlos
├── tools/
│   ├── gen_cats.py     ← art/*.txt → cats.h
│   └── gen_docs.py     ← art/*.txt → imágenes del README
├── docs/*.svg          ← imágenes del README
├── firmware/catpad.hex ← firmware compilado, listo para grabar
├── catpad-via.json     ← definición para VIA
└── qmk.json            ← marca la carpeta como userspace de QMK
```

---

## Créditos y licencia

- Hardware SPIN y keymap de ejemplo original: **[DMQ Design](https://github.com/qmk/qmk_firmware/tree/master/keyboards/dmqdesign/spin)**.
- Firmware: **[QMK](https://github.com/qmk/qmk_firmware)** y su comunidad.
- Gatos, CatBIOS y el resto: hechos para este regalo.

Licencia **GPL-2.0 o posterior** (la misma que QMK y que el keymap original de DMQ Design). Ver [`LICENSE`](LICENSE).
