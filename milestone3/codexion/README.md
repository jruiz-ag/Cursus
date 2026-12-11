*Este proyecto ha sido creado como parte del currículo de 42 por jruiz-ag.*

# Codexion

## Descripción

**Codexion** es una simulación multihilo de concurrencia y arbitraje de recursos escrita en C utilizando hilos POSIX (`pthreads`). Inspirado en el problema clásico de la cena de los filósofos (*Dining Philosophers*), modela un espacio colaborativo de *co-working* donde $N$ personas que programan se sientan en círculo alrededor de un Compilador Cuántico compartido y alternan entre tres estados: **compilar**, **depurar** y **refactorizar**.

Para compilar código cuántico, cada persona debe sostener simultáneamente dos dongles USB —uno a su izquierda y otro a su derecha—, existiendo únicamente $N$ dongles en total sobre la mesa. Tras finalizar cada compilación, ambos dongles entran en un periodo obligatorio de enfriamiento (*cooldown*) antes de poder volver a adquirirse. La simulación coordina el acceso bajo dos políticas de planificación configurables (**FIFO** y **EDF**) y finaliza cuando todas las personas completan el número mínimo de compilaciones requerido o en cuanto alguien supera su límite de tiempo de agotamiento (*burnout*).

## Instrucciones

### Estructura del repositorio

De acuerdo con las especificaciones del proyecto, el archivo `README.md` se encuentra en la raíz del repositorio, mientras que el `Makefile` y los archivos fuente (`.c` y `.h`) se ubican dentro del directorio `coders/`:

```text
.
├── README.md
└── coders/
    ├── Makefile
    ├── codexion.h
    ├── main.c
    ├── parser.c
    ├── allocation.c
    ├── free.c
    ├── errors.c
    ├── main_thread.c
    ├── launch.c
    ├── aux_thread.c
    ├── algorithms.c
    └── time.c
```

### Compilación

Accede al directorio `coders/` y compila el binario usando `make` (compilado con `cc` y las flags `-Wall -Wextra -Werror -pthread`):

```bash
cd coders
make
```

Reglas disponibles en el `Makefile`:

* `make` / `make all`: Compila el ejecutable `codexion`.
* `make clean`: Elimina los archivos objeto (`.o`).
* `make fclean`: Elimina los archivos objeto y el ejecutable `codexion`.
* `make re`: Realiza una recompilación completa (`fclean` seguido de `all`).

### Ejecución

Ejecuta el programa pasando los 8 argumentos obligatorios:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

| Argumento | Descripción | Restricción |
| :--- | :--- | :--- |
| `number_of_coders` | Número de hilos (personas programando) y dongles USB | Entero $\ge 1$ |
| `time_to_burnout` | Tiempo máximo (ms) desde el inicio de la última compilación antes del agotamiento | Entero $\ge 1$ |
| `time_to_compile` | Duración (ms) de la compilación mientras se sostienen 2 dongles | Entero $\ge 1$ |
| `time_to_debug` | Duración (ms) de la fase de depuración | Entero $\ge 1$ |
| `time_to_refactor` | Duración (ms) de la fase de refactorización | Entero $\ge 1$ |
| `number_of_compiles_required` | Número de compilaciones objetivo por persona para finalizar la simulación | Entero $\ge 1$ |
| `dongle_cooldown` | Tiempo de enfriamiento (ms) tras liberar un dongle antes de poder reutilizarlo | Entero $\ge 0$ |
| `scheduler` | Política de arbitraje para dongles disputados | `fifo` o `edf` |

#### Ejemplos de uso

```bash
# 4 coders usando Earliest Deadline First (EDF), 10 ms de cooldown y 5 compilaciones requeridas
./codexion 4 800 200 200 200 5 10 edf

# 5 coders usando First-In, First-Out (FIFO)
./codexion 5 600 150 150 150 3 20 fifo

# Caso límite con 1 solo coder (solo existe 1 dongle; se agota a los ~400 ms)
./codexion 1 400 200 100 100 3 0 fifo
```

## Blocking cases handled

1. **Prevención de interbloqueos (*deadlocks* y condiciones de Coffman):**
   * **Ruptura de la espera circular mediante jerarquía de recursos:** En `idx_dongles()` (`time.c`), cada persona identifica sus dos dongles adyacentes (`id % N` y `(id + 1) % N`) y los ordena por índice (`d1 < d2`). Todos los hilos adquieren siempre primero el dongle de menor índice (`d1`) y después el de mayor índice (`d2`), haciendo imposible la formación de ciclos de espera circular incluso bajo alta contención.
   * **Caso límite de un solo coder:** Cuando `number_of_coders == 1`, solo existe un dongle sobre la mesa. El hilo adquiere `d1`, detecta que no existe un segundo dongle y espera de forma segura en `safe_exit()` hasta que el monitor detecta el agotamiento, evitando bloquearse intentando tomar el mismo mutex dos veces.

2. **Prevención de inanición (*starvation*) y políticas de arbitraje (`FIFO` y `EDF`):**
   * **FIFO (`is_after_fifo` en `algorithms.c`):** Las personas registran su orden de llegada en una cola compartida (`org->heap`) antes de intentar adquirir su primer dongle y solo salen de ella cuando han asegurado ambos dongles y comienzan a compilar, garantizando un acceso ordenado entre vecinos.
   * **EDF (`is_after_edf` en `algorithms.c`):** Compara las marcas temporales `last_compile` entre personas adyacentes que compiten por el mismo dongle, cediendo la prioridad a quien tiene la fecha límite de agotamiento (`last_compile + time_to_burnout`) más próxima.

3. **Gestión del *cooldown* de los dongles:**
   * Cada estructura `t_dongles` almacena `last_use` en el milisegundo exacto en que se libera el dongle tras compilar (`make_compilation()`). En `wait_loop()` (`aux_thread.c`), cualquier hilo que intente tomar un dongle comprueba `(dongle->last_use != -1) && (dongle->last_use + dongle_cooldown > ft_time())` y espera hasta que haya transcurrido el periodo de enfriamiento.

4. **Detección precisa del agotamiento (< 10 ms):**
   * El hilo principal ejecuta un bucle monitor dedicado (`control_burnout()` y `revision_burnout()` en `main_thread.c`) que revisa el estado de todas las personas cada `500 µs`. En cuanto se cumple `(ft_time() - coder->last_compile) > time_to_burnout` para un hilo activo, el monitor imprime `<timestamp> <id> burned out` y propaga la señal de finalización (`kill = 1`) a todos los hilos dentro del margen de tolerancia de 10 ms.

5. **Serialización del log:**
   * Cada transición de estado (`has taken a dongle`, `is compiling`, `is debugging`, `is refactoring`, `burned out`) se imprime manteniendo bloqueado el mutex `org->sensitive`, garantizando líneas atómicas sin mensajes mezclados.

## Thread synchronization mechanisms

### Primitivas de sincronización

* **Mutex por dongle (`org->dongles[i].dongle` — `pthread_mutex_t`):**
  Cada dongle físico está respaldado por su propio mutex que representa la propiedad exclusiva del recurso. Un hilo bloquea `dongles[d1].dongle` y `dongles[d2].dongle` al adquirirlos en `take_dongle()` y los desbloquea inmediatamente después de transcurrir `time_to_compile` en `make_compilation()` (o en `safe_exit()` ante una terminación anticipada).
* **Mutex global de estado y salida (`org->sensitive` — `pthread_mutex_t`):**
  Coordina el acceso a todos los metadatos compartidos (`in_use`, `last_use`, `last_compile`, `compiles_left`, `kill`, `ref_time` y `org->heap`) y serializa la salida estándar (`printf`).
* **Variables de condición y bucle de espera (`org->dongles[i].cond` — `pthread_cond_t` y `dongle_wait()`):**
  Se inicializa una variable de condición por dongle durante la reserva de recursos (`ft_creation()`), y los hilos en espera se suspenden mediante `dongle_wait(org->sensitive)`, que libera `sensitive`, espera `500 µs` (`usleep(500)`) y vuelve a adquirir `sensitive` antes de reevaluar la disponibilidad del dongle, el *cooldown* y la prioridad del planificador.

### Prevención de condiciones de carrera y comunicación *thread-safe* con el monitor

* **Arranque sincronizado (`launch()` en `main_thread.c`):**
  El hilo principal bloquea `org->sensitive` antes de crear los hilos trabajadores con `pthread_create()`. Todos los hilos quedan a la espera sobre `sensitive` al inicio de su bucle hasta que se establecen `ref_time` y el `last_compile` inicial de cada persona, asegurando una referencia temporal $t = 0$ consistente.
* **Protocolo de liberación antes de dormir:**
  Los hilos nunca retienen `org->sensitive` durante las esperas con `usleep()` (únicamente mantienen los mutexes de sus dos dongles mientras compilan). Antes de registrar cualquier log o actualizar `last_compile` / `compiles_left`, el hilo vuelve a bloquear `sensitive` y comprueba que `coder->kill == 0`.
* **Cierre atómico coordinado:**
  Cuando el monitor detecta un agotamiento o comprueba que todas las personas han alcanzado `compiles_left == 0`, adquiere `org->sensitive`, imprime el evento de *burnout* si corresponde, activa `coder->kill = 1` para todos los hilos y libera el mutex. Los hilos trabajadores verifican `kill` en `is_alive()`, `take_dongle()`, `make_compilation()` y `make_debugging()`, saliendo de forma ordenada y liberando cualquier dongle retenido antes de que `pthread_join()` los recoja.

## Recursos

### Referencias clásicas

* **POSIX Threads Programming (LLNL):** <https://hpc-tutorials.llnl.gov/posix/>
* **The Dining Philosophers Problem — Edsger W. Dijkstra (1965):** *Cooperating Sequential Processes* (solución de jerarquía de recursos para romper la espera circular).
* **System Deadlocks — E. G. Coffman Jr., M. J. Elphick, A. Shoshani (1971):** *ACM Computing Surveys* (las cuatro condiciones necesarias para el interbloqueo).
* **Earliest Deadline First (EDF) Scheduling — C. L. Liu & James W. Layland (1973):** *Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment*, Journal of the ACM.
* **Páginas de manual de Linux:** `pthreads(7)` y `gettimeofday(2)`.

### Uso de Inteligencia Artificial

Se han utilizado herramientas de IA durante el desarrollo estrictamente como apoyo al aprendizaje y revisión, siguiendo las directrices de 42:

* **Exploración de conceptos:** Clarificación de patrones de ordenación de mutexes POSIX para evitar *deadlocks* y análisis de casos límite relacionados con `dongle_cooldown` y la ejecución con un único coder.
* **Revisión de código y depuración:** Auditoría de posibles condiciones de carrera entre el hilo monitor y los hilos trabajadores, así como verificación de la liberación de memoria en casos de fallo parcial de reserva.
* **Documentación:** Estructuración y redacción técnica de este archivo `README.md`.

Todo el código en C, las estructuras de datos y la lógica de sincronización han sido escritos, probados y verificados manualmente.