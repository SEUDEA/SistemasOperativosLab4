# Laboratorio 4 — API de Hilos (Pthreads)

**Materia:** Sistemas Operativos  
**Facultad:** Ingeniería de Sistemas — Universidad de Antioquia  
**Práctica:** No. 4  
**Video:** https://youtu.be/u0Pc5FjBH7Q   

---

## (a) Integrantes

| Nombre completo       | Correo institucional         | Número de documento |
|-----------------------|------------------------------|---------------------|
| Mateo Aguirre Duque   | mateo.aguirre@udea.edu.co    | 1152472114          |

---

## (b) Documentación de funciones

A continuación documento cada una de las funciones que escribí para resolver el laboratorio.

### `pi.c` — Cálculo serial de π

#### `double GetTime()`
Esta función la uso en todos los programas para medir tiempo con precisión de microsegundos. Internamente llama a `gettimeofday` y devuelve el tiempo actual como un `double` en segundos.

#### `double f(double x)`
Es la función que se integra para aproximar π. Simplemente evalúa 4/(1+x²) en el punto `x` que recibe.

#### `double CalcPi(int n)`
Aquí está el núcleo del cálculo: aproximo π con la regla del punto medio dividiendo el intervalo [0, 1] en `n` rectángulos. Recibo `n` y devuelvo el valor aproximado de π.

#### `int main(int argc, char *argv[])`
Lee `n` desde la línea de comandos, mido el tiempo justo alrededor de la llamada a `CalcPi` con `GetTime()`, e imprimo el valor de π y el tiempo medido.

---

### `pi_p.c` — Cálculo paralelo de π

Esta es la versión paralelizada de `pi.c`. Las funciones `GetTime()` y `f(x)` son idénticas a la versión serial.

#### `void *calcPiThread(void *arg)`
Es la función que ejecuta cada hilo. Recibe un puntero a un struct `ThreadArgs` con el rango (`inicio`, `fin`) y la constante `fH`. Acumulo la suma parcial en una variable local (sin tocar memoria compartida ni usar mutex), reservo un `double` en el heap con `malloc` para guardar el resultado, y lo devuelvo casteado a `void*`. El hilo principal lo recibe vía `pthread_join` y libera la memoria.

#### `int main(int argc, char *argv[])`
Lee `n` y `T` desde la línea de comandos, reparto el rango [0, n-1] de forma equitativa entre los T hilos (manejando el residuo `n % T` para no perder iteraciones), creo los hilos con `pthread_create`, espero a todos con `pthread_join` y consolido las sumas parciales multiplicándolas por `fH` para obtener π.

---

### `fibonacci.c` — Generador de Fibonacci con hilos

#### `void *calcFibonacci(void *arg)`
Es la función del único hilo trabajador. Recibe un puntero a un struct con el arreglo compartido y el tamaño N, inicializa `fib[0] = 0`, `fib[1] = 1` y completa el resto del arreglo iterativamente con `fib[i] = fib[i-1] + fib[i-2]`.

#### `int main(int argc, char *argv[])`
Lee N desde la línea de comandos, reservo el arreglo con `malloc`, creo un único hilo trabajador, me bloqueo con `pthread_join` esperando a que termine, imprimo la secuencia y libero la memoria con `free`.

---

### `fibonacci_serial.c` — Fibonacci sin hilos (para análisis comparativo)

Implementé esta versión sin hilos únicamente para tener una referencia de tiempo y compararla con la versión multihilo, como pide la guía.

#### `int main(int argc, char *argv[])`
Calcula N números de Fibonacci en un único hilo, mide el tiempo con `GetTime()` e imprime el tiempo total junto con los primeros 10 valores.

---

## (c) Problemas encontrados y soluciones

Durante el desarrollo me enfrenté a varios problemas que vale la pena documentar:

| Problema | Causa | Cómo lo resolví |
|----------|-------|-----------------|
| No tenía claro cómo devolver un valor desde un hilo en C | `pthread_create` solo permite que la función del hilo retorne un `void*`, pero yo quería devolver un `double` con la suma parcial | Reservé el resultado en el heap con `malloc`, devolví el puntero casteado a `void*`, y en `main` lo recibí con `pthread_join` y lo casteé de vuelta a `double*` antes de liberarlo |
| Segmentation fault en `fibonacci.c` cuando intentaba imprimir el arreglo | Estaba accediendo al arreglo desde `main` antes de que el hilo trabajador terminara de escribirlo | Agregué `pthread_join` antes del bucle de impresión, lo que garantiza que el arreglo está completamente lleno cuando `main` lo lee |
| `FileNotFoundError` al guardar el gráfico de Speedup desde el notebook | El `plt.savefig` tenía una ruta relativa (`../data/rendimiento/`) que dependía del directorio desde donde lanzara Jupyter, y no siempre coincidía con la ubicación real del archivo | Cambié la ruta relativa por una ruta absoluta para que el guardado funcionara sin importar desde dónde abriera el notebook |

---

## (d) Pruebas realizadas

### `pi_s` — Verificación de correctitud

Ejecuté la versión serial con `n = 1,000,000` para verificar que el cálculo de π fuera correcto:

```
$ ./pi_s 1000000
π ≈ 3.141592653589764
Tiempo: 0.005110 segundos
```

El valor obtenido coincide con π ≈ 3.14159265 hasta los primeros decimales significativos, así que el programa funciona como se espera.

![Ejecución pi_s](data/correctitud/pi_s_correctitud.png)

---

### `pi_p` — Verificación de correctitud y consistencia con distintos números de hilos

Probé la versión paralela con 1, 2 y 4 hilos para confirmar que la partición del rango y la consolidación de las sumas parciales fueran correctas:

```
$ ./pi_p 1000000 1
π ≈ 3.141592653589764
Tiempo: 0.004225 segundos

$ ./pi_p 1000000 2
π ≈ 3.141592653589899
Tiempo: 0.004914 segundos

$ ./pi_p 1000000 4
π ≈ 3.141592653589876
Tiempo: 0.003087 segundos
```

Los tres resultados convergen a π independientemente del número de hilos. Las pequeñas variaciones en los últimos decimales son esperadas porque el orden de las sumas en punto flotante no es determinista cuando se ejecutan en paralelo.

![Ejecución pi_p](data/correctitud/pi_p_correctitud.png)

---

### `fibonacci` — Verificación de la secuencia

Verifiqué que la secuencia generada fuera correcta:

```
$ ./fibonacci 10
0 1 1 2 3 5 8 13 21 34

$ ./fibonacci 15
0 1 1 2 3 5 8 13 21 34 55 89 144 233 377
```

Ambas salidas coinciden con la definición F(-2)=0, F(-1)=1, F(n)=F(n-1)+F(n-2).

![Ejecución fibonacci 10](data/correctitud/fibonacci_10.png)

![Ejecución fibonacci 15](data/correctitud/fibonacci_15.png)

---

### `fibonacci_serial` — Tiempo para N grande

Para el análisis comparativo del notebook ejecuté la versión sin hilos con N = 100,000:

```
$ ./fibonacci_serial 100000
N = 100000 elementos calculados
Tiempo: 0.001103 segundos
Primeros 10: 0 1 1 2 3 5 8 13 21 34
```

![Ejecución fibonacci_serial 100k](data/correctitud/fibonacci_serial_100k.png)

---

### Mediciones de rendimiento para el notebook

Ejecuté la versión serial y la paralela con `n = 2,000,000,000` para construir la tabla de Speedup y Eficiencia. Mi máquina tiene 16 núcleos físicos (`nproc = 16`), así que medí hasta 32 hilos (2× el número de núcleos):

| Medición | Tiempo (s) | Pantallazo |
|----------|------------|------------|
| Ts (serial)       | 3.469646 | [medicion_ts.png](data/rendimiento/medicion_ts.png) |
| Tp con 1 hilo     | 3.650055 | [medicion_tp_1hilo.png](data/rendimiento/medicion_tp_1hilo.png) |
| Tp con 2 hilos    | 1.897771 | [medicion_tp_2hilos.png](data/rendimiento/medicion_tp_2hilos.png) |
| Tp con 4 hilos    | 1.028350 | [medicion_tp_4hilos.png](data/rendimiento/medicion_tp_4hilos.png) |
| Tp con 8 hilos    | 0.786954 | [medicion_tp_8hilos.png](data/rendimiento/medicion_tp_8hilos.png) |
| Tp con 16 hilos   | 0.637460 | [medicion_tp_16hilos.png](data/rendimiento/medicion_tp_16hilos.png) |
| Tp con 32 hilos   | 0.569600 | [medicion_tp_32hilos.png](data/rendimiento/medicion_tp_32hilos.png) |

El gráfico de Speedup generado a partir de estos datos está disponible en [data/rendimiento/grafico_speedup.png](data/rendimiento/grafico_speedup.png) y dentro del notebook.

![Gráfico de Speedup](data/rendimiento/grafico_speedup.png)

---

## (e) Video de sustentación

**Enlace:** https://youtu.be/u0Pc5FjBH7Q

---

## (f) Manifiesto de transparencia — Uso de IA generativa

Durante el desarrollo me apoyé en IA generativa (Claude) en los siguientes puntos:

| Punto de uso | Herramienta | Descripción |
|--------------|-------------|-------------|
| Dudas sobre Pthreads en C | Claude | Consulté cómo pasar argumentos a un hilo con un struct y cómo retornar un valor (un `double`) desde el hilo al `main` usando `void*` |
| Redacción del análisis del notebook | Claude | Pedí apoyo para redactar de forma más clara las explicaciones sobre Speedup, eficiencia y el rol de `pthread_join` |

---

## (g) Conclusiones

1. **El overhead de los hilos existe y es medible.** Mi `Tp(1) = 3.6501 s` fue aproximadamente un 5.2% más alto que `Ts = 3.4696 s`. Esto me confirmó que crear y sincronizar un hilo tiene un costo fijo que no desaparece aunque solo haya un hilo, y que ese costo solo se compensa cuando el trabajo computacional es suficientemente grande.

2. **El Speedup real nunca alcanza el ideal.** Con 32 hilos en una máquina de 16 núcleos físicos obtuve un Speedup máximo de **6.09×**, muy por debajo del ideal teórico de 32×. Esto es una manifestación concreta de la Ley de Amdahl: la fracción serial del programa (inicialización, suma final, I/O) impone un techo a la ganancia máxima alcanzable.

3. **La eficiencia se degrada a medida que agrego hilos.** Pasé de una eficiencia de ~0.95 con 1 hilo a apenas ~0.19 con 32 hilos. Al superar el número de núcleos físicos, los hilos adicionales solo pueden ejecutarse mediante hyperthreading compartiendo recursos de hardware, así que la ganancia marginal de cada hilo nuevo se reduce drásticamente.

4. **`pthread_join` no es solo sincronización, es correctitud.** En `fibonacci.c` sin `pthread_join` el `main` podría intentar imprimir el arreglo antes de que el hilo trabajador lo llenara, produciendo basura o un segmentation fault. El `join` establece la barrera que garantiza que todas las escrituras del trabajador son visibles para `main` antes de continuar.

5. **El paralelismo no siempre mejora el rendimiento.** La comparación entre `fibonacci.c` y `fibonacci_serial.c` me lo dejó claro: calcular 100,000 números de Fibonacci toma apenas ~1.1 ms sin hilos, así que el overhead de crear y sincronizar un hilo es comparable o mayor al trabajo real. El valor de `fibonacci.c` en este laboratorio es pedagógico (entender memoria compartida y sincronización), no de velocidad.

6. **Una buena partición del trabajo es esencial para escalar.** En `pi_p.c` distribuí el rango [0, n-1] entre los T hilos manejando explícitamente el residuo `n % T`, para que ningún hilo tuviera notablemente más carga que otro. Un desbalance haría que el Speedup quedara limitado por el hilo más lento.

---

## (h) Notebook de análisis

El archivo [`analisis.ipynb`](analisis.ipynb) contiene todos los resultados experimentales y el análisis de rendimiento:

- **Sección 1:** Mediciones de Ts y Tp, tabla de Speedup/Eficiencia y gráfico de líneas para el cálculo paralelo de π.
- **Sección 2:** Resultados de ejecución de Fibonacci, comparación con la versión sin hilos y análisis del diseño multihilo.
