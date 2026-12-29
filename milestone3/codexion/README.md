*Este proyecto ha sido creado como parte del currículo de 42 por jruiz-ag.*

# Codexion

## Descripción

Codexion es una simulación de concurrencia en C con hilos POSIX. Modela a
personas que programan sentadas en círculo: cada una alterna entre compilar,
depurar y refactorizar. Para compilar necesita adquirir los dos dongles
adyacentes; hay un dongle por persona y cada recurso tiene un tiempo de
enfriamiento obligatorio después de liberarse.

El programa coordina las solicitudes con una cola de prioridad y ofrece dos
políticas:

- **FIFO**: prioridad por orden de llegada de la solicitud.
- **EDF** (*Earliest Deadline First*): prioridad por el deadline más próximo,
  calculado como `last_compile_start + time_to_burnout`. En caso de empate se
  usa la secuencia de llegada.

Un hilo monitor comprueba el agotamiento y detiene la simulación cuando alguien
supera su deadline o cuando todos los coders alcanzan el objetivo de
compilaciones.

## Instrucciones

### Estructura

El `Makefile` está en la raíz del proyecto. El ejecutable se genera en esa
misma ubicación y los fuentes se organizan dentro de `coders/`:

```text
.
├── Makefile
├── README.md
└── coders/
    ├── allocation.c
    ├── arbiter.c
    ├── coder_thread.c
    ├── codexion.h
    ├── errors.c
    ├── free.c
    ├── heap.c
    ├── main.c
    ├── monitor_thread.c
    ├── parser.c
    ├── time.c
    ├── utilities.c
```

Todos los fuentes y el header están dentro de `coders/`. El Makefile coloca
los objetos compilados en `coders/obj/` y el ejecutable `codexion` en la raíz.

Responsabilidades principales:

- `main.c`, `parser.c` y `errors.c`: entrada del programa, validación de
  argumentos y mensajes de error.
- `allocation.c` y `free.c`: inicialización y liberación de la organización y
  sus recursos.
- `heap.c` y `arbiter.c`: cola de prioridad y selección de solicitudes de
  dongles.
- `monitor_thread.c`: monitorización de deadlines, burnout y concesión de
  solicitudes.
- `coder_thread.c`, `utilities.c` y `time.c`: ciclo de trabajo de cada coder,
  adquisición de dongles y utilidades temporales.

### Compilación y pruebas

Ejecuta los comandos desde el directorio que contiene el `Makefile`:

```bash
make
```

El proyecto se compila con `cc`, `-Wall -Wextra -Werror` y `-pthread`.

Targets disponibles:

```bash
make          # Compila codexion
make clean    # Elimina coders/obj/
make fclean   # Elimina los objetos y el ejecutable
make re       # Limpia y recompila
make test     # Ejecuta las pruebas con Helgrind y Memcheck
```

`make test` requiere Valgrind. Ejecuta Helgrind para detectar problemas de
sincronización y Memcheck para comprobar errores de memoria y fugas. La
instrumentación ralentiza los hilos y puede cambiar el resultado temporal
—incluido provocar un burnout en una carga que termina sin instrumentación—,
por lo que no debe usarse para medir el rendimiento normal.

### Ejecución

El programa requiere exactamente ocho argumentos:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> \
    <time_to_debug> <time_to_refactor> <number_of_compiles_required> \
    <dongle_cooldown> <scheduler>
```

| Argumento | Significado | Restricción |
|---|---|---|
| `number_of_coders` | Número de coders y dongles | Entero mayor o igual que 1 |
| `time_to_burnout` | Tiempo máximo, en ms, desde el inicio de la última compilación hasta el deadline siguiente | Entero positivo |
| `time_to_compile` | Duración de la compilación, sosteniendo dos dongles | Entero positivo |
| `time_to_debug` | Duración de debugging | Entero positivo |
| `time_to_refactor` | Duración de refactoring | Entero positivo |
| `number_of_compiles_required` | Objetivo de compilaciones por coder | Entero positivo |
| `dongle_cooldown` | Tiempo, en ms, que cada dongle permanece indisponible tras liberarse | Entero mayor o igual que 0 |
| `scheduler` | Política de arbitraje | Exactamente `fifo` o `edf` |

El subject define que la simulación se detenga cuando todos hayan completado
`number_of_compiles_required` compilaciones. `compiles_left` se decrementa al
finalizar cada compilación; el monitor detiene la simulación cuando todos los
coders alcanzan el objetivo. Por ello, no se espera a que termine el debugging
o el refactoring posteriores a la última compilación requerida.

Ejemplos:

```bash
./codexion 4 800 200 200 200 5 10 edf
./codexion 5 600 150 150 150 3 20 fifo
./codexion 1 400 200 100 100 3 0 fifo
```

Con un único coder solo hay un dongle, por lo que no puede completar una
compilación que requiere dos; el monitor terminará la ejecución por burnout.

## Diseño y sincronización

### Cola y arbitraje

`coders/heap.c` implementa un heap binario almacenado en un array. Cada
solicitud contiene el ID del coder, su secuencia de llegada y su deadline. FIFO
ordena por secuencia; EDF ordena por deadline y desempata por secuencia.

`coders/arbiter.c` selecciona las solicitudes elegibles. El monitor central
examina las solicitudes y solo puede conceder una cuando
ambos dongles están disponibles y han terminado su cooldown. Al concederla,
marca los dos recursos como reservados, elimina la solicitud y despierta al
coder. La selección de candidatos tiene en cuenta esa disponibilidad, que
depende del estado de los dongles y no solo del orden del heap.

En el arranque EDF se aplica una primera ventana: se favorecen los IDs internos
pares (las etiquetas visibles impares) durante aproximadamente la mitad de
`time_to_compile`; después se permite competir a todos los IDs. Esta fase busca
organizar el lanzamiento inicial en tandas. La prioridad EDF sigue definiendo
el orden de las solicitudes elegibles según sus deadlines.

### Blocking cases handled

- **Deadlock por adquisición circular:** el árbitro reserva atómicamente ambos
  dongles bajo el mutex de estado. El coder adquiere después los mutexes físicos
  en orden creciente de índice (`d1` y luego `d2`), y los libera al acabar la
  compilación o al salir.
- **Despertares sin concesión:** cada coder espera en su condición con el
  predicado `granted || kill`; despertar por sí solo no autoriza a avanzar.
- **Cooldown:** `last_use` se actualiza al devolver cada dongle. El árbitro solo
  lo considera elegible una vez vencido el intervalo configurado.
- **Burnout:** el monitor compara el tiempo desde `last_compile` con
  `time_to_burnout`, registra el agotamiento y marca a los coders para terminar.
  El subject exige que el log de burnout aparezca dentro de los 10 ms del
  deadline; la latencia observada también depende de la planificación del
  sistema y del trabajo que realice el monitor en cada ciclo.
- **Un coder:** el caso de un solo coder se maneja por separado para evitar
  intentar adquirir dos veces el mismo mutex de dongle.

### Thread synchronization mechanisms

- **Mutex de estado `sensitive`:** protege la cola, las reservas lógicas
  (`in_use`), `granted`, `kill`, los timestamps y los contadores compartidos.
  También serializa los mensajes de log.
- **Mutex por dongle:** representa la propiedad física exclusiva del recurso.
  Se mantienen durante la compilación, no durante debugging ni refactoring.
- **Condición por coder:** `dongle_wait()` espera bajo `sensitive` en un bucle
  hasta que el árbitro marca `granted` o el monitor marca `kill`. Al devolver
  los dongles, `free_dongles()` borra la concesión y registra el cooldown.
- **Monitor:** el hilo principal revisa prioridades y deadlines periódicamente.
  En burnout hace broadcast de las condiciones para que los coders bloqueados
  puedan observar `kill` y salir. Las fases de trabajo comprueban `kill` entre
  intervalos cortos de espera.

### Logs

Cada transición se imprime como una línea con timestamp en milisegundos e ID
visible del coder:

```text
timestamp_in_ms X has taken a dongle
timestamp_in_ms X is compiling
timestamp_in_ms X is debugging
timestamp_in_ms X is refactoring
timestamp_in_ms X burned out
```

La adquisición de los dos dongles genera dos mensajes `has taken a dongle`.
Las líneas se escriben mientras `sensitive` está bloqueado para que no se
mezclen entre hilos.

## Recursos

- **POSIX Threads Programming (LLNL):** <https://hpc-tutorials.llnl.gov/posix/>
- **Dining Philosophers Problem — Edsger W. Dijkstra (1965):**
  *Cooperating Sequential Processes*.
- **System Deadlocks — E. G. Coffman Jr., M. J. Elphick y A. Shoshani (1971):**
  *ACM Computing Surveys*.
- **EDF Scheduling — C. L. Liu y James W. Layland (1973):**
  *Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment*.
- Páginas de manual: `pthreads(7)`, `gettimeofday(2)`, `usleep(3)` y
  `pthread_cond_wait(3)`.
- Subject oficial del proyecto de Codexion de 42.

### Uso de Inteligencia Artificial

Se utilizaron herramientas de IA como apoyo para:

- aclarar conceptos de POSIX threads, heap, FIFO/EDF, deadlines y cooldown;
- estructurar y actualizar esta documentación.

Las sugerencias se revisaron frente al código y al subject; la responsabilidad
de entender, validar y defender la implementación corresponde al autor.
