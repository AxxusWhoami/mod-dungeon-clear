# Changelog — mod-dungeon-clear

Todos los cambios del upstream sincronizados, agrupados por categoria.

---

## Internacionalizacion (en curso)

- **Sistema nativo de localizacion**: todos los textos visibles al jugador escritos por el modulo (comandos `.dc`, mensajes del addon, chat de progreso, razones de pausa/desactivacion, espectador, detalles del panel de estado) migran a las tablas nativas de AzerothCore `module_string` (ingles) y `module_string_locale` (traducciones), que ObjectMgr carga en memoria al arrancar. Nueva capa `DcLoc` (Str/Fmt) que resuelve el idioma por sesion del receptor: en las negativas al dueno del bot via el master, y en los CHAT difundidos al grupo via el dueno de la corrida.
- Localizados todos los sitios del modulo: `DungeonClearCommand.cpp`, `DungeonClearAddonHook.cpp`, `DcSpectator.cpp`, `DungeonClearChatActions.cpp`, la familia engage/advance (`DcEngageActions.cpp`, `DcAdvanceAction.cpp`), utilidades (`DcCombatPurge`, `DcRezRecovery`, `DcStrandedRecovery`, `DungeonClearRoomTrashValue`, `DcStatusPublisher`) y los mensajes de fallo de llenado de colas (RDF/BG). Los tokens de estado del protocolo (`paused`, `pulling`, `fighting_boss`, etc.), los prefijos `DC\t`/`CHAT\t`/`ERROR\t`, la razon maquina `All bosses cleared!` y el sufijo `Type 'dc on'...` se quedan en ingles a proposito: los parsean el addon y el arnes de pruebas.
- SQL semilla creado: `data/sql/db-world/module_string.sql` (247 ids en ingles) y `module_string_locale.sql` (247 ids x 8 locales: koKR, frFR, deDE, zhCN, zhTW, esES, esMX, ruRU = 1976 traducciones). Cargar con mysql contra acore_world y recargar en juego con `.reload module_string`.
- Cobertura verificada: todo id usado en C++ existe en el enum `DcLocString` y tiene fila en ambas tablas; ningun locale queda incompleto.

### Correcciones de la capa de localizacion (2026-12-07)

- **Fix-L01 (crash)**: `DcLoc.cpp` ya no llama al getter de 3 argumentos de ObjectMgr para module strings: en fila faltante devuelve un puntero mal tipado que tumba el worldserver al desreferenciar. Ahora `DcLoc::Str` lee la store directamente, cae al ingles (enUS) si el locale del receptor no tiene fila, y si el id falta por completo registra el error una vez por id y devuelve un marcador visible sin llaves (seguro para cualquier `Fmt`).
- **Fix-L02 (publisher)**: la fase "recovering" del panel de estado ya no muestra el texto en duro: usa la fila `StuckReplanning` traducida.
- **Fix-L03 (razones de desactivacion)**: los cuatro cierres de corrida por muerte (wipe, sin resurrecter, timeout de rez, muerte sin rez) van via `DcLoc` (ids 141-144), con el sufijo "Type 'dc on'..." dentro de las traducciones; el arnes de pruebas sigue truncando sobre la cadena ya resuelta.
- **Fix-L04 (atasco de evento)**: nuevo mensaje localizado "No puedo avanzar el evento '{}' solo. Resuelvelo y sigo, o usa `dc skip`." (id 323, `EventCantProgressStalled`), reemplaza el literal en duro en `DcEngageActions.cpp`; el id 150 antiguo se retira como `EventCantProgressLegacy` sin llamadas.
- **Fix koKR**: la fila del id 5 tenia el formato antiguo `%s`; ahora usa `{}` y la grafia correcta.
- **Build**: `DcLoc.cpp` ya no incluye cabeceras de locale del core (`LocaleEnUS.h`) que no estan en la ruta de includes de modulos; el fallback de consola usa enUS como indice 0. Los receptores `Player*` de los comandos `.dc test` (`plan start`, `list`, `gear`) estan declarados o pasan `nullptr` explicito.

### Cobertura completa de la localizacion (2026-12-08)

- Barrido final de textos en ingles visibles al jugador; 15 ids nuevos (324-339, el error "criatura no es jefe" reutiliza el id 123 existente) en enum + ambas semillas:
  - Frases de espera del panel de estado, antes en duro en `DcPartyState` y `DcSmartRest`: "Waiting on X (out of range / low HP / low mana)", "Smart Rest: waiting on X (hp/mana %)", "+N mas", "X esta saqueando" y el fallback de recuperacion de rez "Recuperando a un miembro del grupo caido."
  - Errores del panel del addon (`DungeonClearAddonHook`): "no eres el lider", "la criatura {} no es un jefe de esta mazmorra" y "pull requiere off/on/dynamic"; y los tres errores de `DcSettings` que el panel muestra (ajuste desconocido / no modificable / sin corrida activa), resueltos con locale de reino (consola).
- Verificado: 247 ids en enum sin duplicados = 247 filas enUS = 1976 traducciones (247 x 8), sin huecos ni ids huerfanos; ningun sitio de jugador queda con literal en duro.
- Los tokens de maquina/protocolo y los mensajes solo-de-log siguen en ingles a proposito (razones internas de fase, trazas, lineas de testdeck).

---

## Sincronizacion 2026-12-02 (commits 484c802 → 92b250f)

### Lider de corrida (eleccion)

- **El lider es siempre el main tank de playerbots**: se elimino el ajuste `DungeonClear.LeaderElection`; la eleccion ahora vive en `DcLeaderElection.h` y sigue al tanque principal que playerbots ya designa. La documentacion aclora los casos muertos y no-tanque donde el main tank no es candidato.
- Nuevos tests: `TestLeaderElection.cpp`

### Correcciones

- **Engage**: soltar un "sticky" de engage-trash que la banda de corredor ya dejo atras
- **Karazhan**: seguir los ids de boss ordenados por DBC de AC #28315 (el orden de los bosses cambia con el fix del core)
- **Compatibilidad de core**: las llamadas de cooldown de hechizos se enrutan a traves de un shim de SpellHistory (`DcSpellCooldownCompat.h`), para compilar contra nucleos con y sin la nueva API de cooldowns

### Otros

- Limpieza de la eleccion de lider en la documentacion de registro y conf

---

## Sincronizacion 2026-11-10 (commits 75c1c05 → 484c802)

### Nuevas mazmorras y bandas

- **Blackfathom Deeps**: anadido completo — puzzle de salto, pasaje de Sarevess, Fires of Aku'mai
- **Zul'Gurub**: Arlokk anadida al clear; se tira la basura alrededor del Gong of Bethekk antes de tocarlo; se fuerza a Jeklik fuera de su repisa
- **Ahn'Qiraj (templo)**: Ouro anadido al clear; el tanque se mantiene fuera del monticulo mientras esta sumergido
- **Onyxia**: anadida a `.dc test`, equipada como WotLK
- **Clasicos en test run**: ZG, AQ20, AQ40 y Onyxia disponibles en `.dc test`

### Mejoras de eventos de mazmorra

- **BRD — Grim Guzzler**: barriles de Hurley, reto de Ribbly, carrera de cerveza de Rocknot
- **BRD — Tomb of the Seven**: mustar, reto de Doom'rel, auto-reinicio al resetear
- **BRD — Lyceum**: braziers — cazar Flame Keepers, cargar antorchas, moverse en grupo
- **BRD — Iron Hall**: pelear alrededor del fuego de los Ironhand Guardians
- **BRD — salon del Emperador**: pre-limpiar en orden y nunca despertarlo antes de tiempo
- **UBRS — Dragonspine Door y Dragonspire Hall**: eventos completos
- **UBRS — Altar de Blackrock**: mustar, ritual, incarceradores, liberacion de Emberseer
- **UBRS — Rookery**: cruzar por un carril disenado, limpio de trampas de huevos
- **UBRS — Blackrock Stadium**: mustar, iniciar, aguantar Rend y Gyth
- **UBRS — The Beast**: campamento al sur de su linea de evade, pre-limpieza de la sala de Drakkisath
- **Eventos party-wide**: cadenas off-mesh (RawPath, volumenes de caida) y bendicion de respiracion acuatica
- **Panel de estado**: los eventos repetibles ya no leen Alive para toda la corrida; un boss saltado tambien cierra el evento repetible anterior; reporta eventos scriptados, natacion y planificacion de ruta

### Correcciones de juego

- **Deadmines**: Sneed se ancla al Shredder de Sneed para que aparezca en el roster
- **Maraudon**: se limpia la ala de dungeon-finder que el grupo encolo
- **Stratholme**: los critters trampa caidos se desparecen a 6yd en vez de 20; rescate de grupo que cae por el agujero del callejon de trampas Scarlet
- **Karazhan**: rescate de grupo arrastrado bajo la Guardian's Library
- **Loot**: siempre saquear cofres de encuentro; retener el fin de corrida hasta que el ultimo boss sea saqueado
- **Queue fill**: mantener el grupo rellenado hasta que el jugador abandone el grupo
- **Pull**: un boss forzado mantiene el camino que su engage inicio; seguir forzando un boss de pull-back cuyo pull falla
- **Combat**: atacantes no vistos ya no mantienen cerrado el hatch de combate fantasma
- **Nav**: un boss en podio sin ruta de stock se juzga por linea de vista, no como un piso abajo
- **Assist**: dejar un objetivo al que ninguna ruta o caminar puede alcanzar; frenar el ping-pong leader-assist / advance 5yd; el Blizzard de Aran no es un holder
- **Rez**: resetear los relojes NoRezzer cuando todos estan de pie; reconocer clases que conocen un resurreccion propio; nunca detener la corrida sobre el cadaver del lider
- **Stall**: no mas stalls falsos del fallback o del arbiter
- **Roster**: los bosses de pooled-spawn se re-anclan en el spawn donde la criatura viva esta; encontrar bosses de ICC / Ruby Sanctum en dificultad heroica
- **Raid muster**: las lineas de chat de mustar y wipe mostraban un guion corrupto
- **Status**: solo nombrar un evento que Drive sigue ejecutando
- **Molten Core**: limpiar Baron Geddon antes que Shazzrah
- **Raids estilo**: slots de boss-state como int32, como Molten Core los declara

### Mejoras de Test Run / Testdeck

- Reconstruir estrategias de miembros despues de agrupar para que todos tengan avoid aoe
- Acreditar un kill de mascara al boss, no a un objetivo que comparte su bit
- Registrar loot raro-o-mejor en el record de corrida
- Mostrar loot acumulado en la tarjeta de Live run
- CI de testdeck arreglado en Starlette 1.10 y ubuntu 26.04
- CI de gtest: parchear `<utility>` faltante del core upstream antes de compilar

### Mejoras de lider / run owner

- El tanque que mantiene la corrida conserva el lider
- Una sola corrida por grupo, indicado en los comentarios de eleccion
- Transferir el wing latch cuando `dc on` mueve la corrida
- Limpiar el wing latch del dueno anterior cuando `dc on` mueve la corrida

### Mejoras del Lab

- Deletrear `DcLab::Unit` en DcLabOracles.cpp

---

## Sincronizacion 2026-10-16 (commits 587b8ff → da0bdfb)

- **Compatibilidad de build**: nombres de exclusion pools bajo ambas convenciones de enumeradores (Dps/Attacker/Tank vs DpsTarget/DebuffTarget/TankTarget) via `DcPlayerbotsExclusionType.h`
- **Gate de comida/buff**: aplicar comida/worldbuff solo al entrar a la mazmorra, nunca quitar worldbuff
- **Herramientas**: `dungeon_model.py --no-rings` dibuja solo el layout de spawns; `gen_navmap.py` renderiza navmesh a PNG
- **Testdeck**: embedding por iframe opt-in via `allowed_frame_ancestors`

---

## Sincronizacion 2026-10-08 (commits 0b6dd16 → d224254)

- **Pull Lab**: sistema completo de laboratorio de trazas con grabador, oraculos, runner y museo de regresion
- **Correcciones de pull**: el tanque se une a peleas donde solo tiene flag de combate; el reaper pasivo ya no elimina el hold de scout-aggro; el DPS mantiene cada accion esperando al threat del tanque
- **Correcciones de Stratholme**: rompe tres deadlocks; deja de actuar sobre estado de un objetivo anterior
- **Correccion de Black Morass**: divide el salto de portal P4 a P2 a traves del vado
- **Correccion de build**: lee PlayerbotAIConfig bajo ambas convenciones de nombre

---

## Sincronizacion 2026-10-02 (commit 60f3d98)

- **Compatibilidad de movimiento**: soporte para mod-playerbots #2747 movement via `DcPbCompat.h`

---

## Sincronizacion 2026-09-29 (commits bbf3442 → b501c63)

- **BRD**: dividido en Detention Block y Upper City
- **BRS**: dividido en LBRS y UBRS
- **Testdeck**: resolucion de tokens de mazmorra retirados via aliases de catalogo; soak lock creado perezosamente para Python 3.9

---

## Mejoras propias (no del upstream)

- **Seguridad del addon hook**: 19 correcciones en `DungeonClearAddonHook.cpp` incluyendo validacion de dueno de corrida, validacion de entradas de boss, throttle de comandos, validacion de parametros, y sincronizacion de settings. Estas mejoras se preservan en cada sincronizacion.

### Correcciones de protocolo del addon (2026-12-06)

- **Fix-I01 (throttle por clave)**: el limitador de peticiones ahora distingue cada ajuste en los comandos `set`/`reset`. Antes, aplicar varios ajustes seguidos (o mover un deslizador del panel) descartaba todo menos el primero dentro de la ventana; los ajustes parecian guardarse en el panel pero el servidor conservaba el valor viejo. El limite anti-spam sigue activo, pero por ajuste individual.
- **Fix-I02 (avisos vs errores)**: los mensajes informativos ya no viajan como "ERROR". El panel del addon interpretaba cualquier ERROR como "el tanque se fue del grupo" y apagaba el panel; el aviso de "valor ajustado al rango" ahora va como NOTICE, y la ausencia de tanque usa un codigo dedicado (NOTANK) para que solo ese caso real apague el panel.
- **Fix-I05 (limite de 255 bytes)**: el cliente 3.3.5 trunca (o descarta) los mensajes del canal de addon de mas de 255 bytes, y una linea truncada corrompe las filas de ajustes/estado en el panel. Ahora se recortan al enviar.
- **~~Fix-I06~~ (revertido por Fix-S01)**: limitaba el seguimiento por nombre al tanque lider de la corrida, rompia la rotacion entre bots y bloqueaba a los GMs fuera del grupo. Sustituido por la puerta unica `IsWatchable` (grupo propio para jugadores, cualquier bot del mapa para GMs, nunca en battleground/arena).
- Ademas se corrigio el formato de porcentaje en el mensaje de ajuste de valor (`.1` → `.1f`).

### Seguridad, estabilidad y rendimiento del puente addon (2026-12-07)

- **Fix-S01 (espectador)**: la camara solo aceptaba cualquier bot vivo del mapa. Ahora `IsWatchable` es la puerta unica: los jugadores normales solo pueden mirar bots de SU grupo y nunca en battleground/arena; los GMs (security >= SEC_GAMEMASTER) mantienen el alcance completo. Afecta a todos los puntos de entrada (asiento por defecto, roster, busqueda por nombre, ciclado y re-resolucion periodica).
- **Fix-S02 (crash)**: un bot observado que cambiaba de mapa (fin de corrida, port de wipe) dejaba el farsight/m_seer de sus espectadores apuntando a una unidad actualizada por el hilo de OTRO mapa hasta el retarget de 2s. Ahora `OnPlayerBeforeTeleport` suelta a esos espectadores (o termina su camara) en el momento, igual que en el logout; los teleports dentro del mismo mapa no afectan.
- **Fix-S03 (crash)**: `g_overrides` en DcSettings se leia desde todos los hilos de mapa y se escribia/borraba desde el hilo world y desde OnPlayerLogout — un erase compitiendo con un find sobre un unordered_map es comportamiento indefinido. Protegido con `std::shared_mutex`: lecturas compartidas, escrituras exclusivas.
- **Fix-S04 (tanque muerto)**: con el tanque lider muerto a mitad de corrida, `FindLeaderTank` devolvia null y todos los comandos del panel fallaban con NOTANK durante la ventana de resurreccion. Nuevo `DungeonClearDispatch::ResolveRunTank` reintenta con `FindRunOwner` (vivo o muerto), y el `set` de ajustes usa el mismo fallback.
- **Fix-S05 (anti-spoof del addon)**: los envios de STATUS/BOSS/CHAT del publisher iban firmados con el GUID del bot, y el filtro anti-spoof del addon (solo acepta lineas DC cuyo remitente es el propio jugador) los descartaba — el panel nunca mostraba los push. Ahora `DcStatusPublisher::SendAddonMessage` firma un paquete por receptor con el GUID y nombre del RECEPTOR, y recorta a 255 bytes en frontera UTF-8.
- **Fix-S06 (modulo desactivado)**: un panel aparcado con su heartbeat inundaba el chat con un ERROR por ping. Ahora responde con un NOTICE como maximo una vez por minuto por jugador (NOTICE, no ERROR: no debe tumbar el panel), y el comando `go` sin tanque tambien usa el codigo NOTANK dedicado.
- **Fix-S07 (validacion estricta)**: `set` exigia consumo total del numero con strtod pero aceptaba hex ("0x1B") y grafias infinity/nan; ahora rechaza cualquier valor con `x/X` y exige consumo total. `go` usa strtoll y rechaza entradas por encima de UINT32_MAX que en builds de 32 bits se desbordaban a negativos.
- **Fix-S08 (rendimiento)**: el subcomando `wing`, sin cooldown propio, recargaba la lista de alas en cada pulsacion mantenida del boton; ahora comparte la ventana de 2s de `bosses`.
- **Fix-S09 (rendimiento)**: los polls read-only (status/bosses) van por jugador, asi que una raid de 40 paneles ejecutaba 40 recorridos de lista de bosses por segundo. Ahora el primer poll del grupo en la ventana responde para todos (`IsGroupReadThrottled`, clave GUID-de-grupo + subcomando), con la cache acotada (purga de entradas >10s al superar 512).
