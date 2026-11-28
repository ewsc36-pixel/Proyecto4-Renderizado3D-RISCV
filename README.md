# Proyecto 4 — Renderizado 3D con RISC-V y aritmética de punto fijo

**Tecnológico de Costa Rica — Escuela de Ingeniería Electrónica**  
EL 3310 Diseño de Sistemas Digitales · II semestre 2026  
Profesor: Kaleb Alfaro Badilla, M.Sc.

**Integrantes:**
- [Ennos Saldaña Caseres 2023218432]
- [Cristhian Navas Salinas ]

## 1. Descripción

El proyecto adapta el código de referencia en C para representar un cubo tridimensional de ocho vértices y doce aristas mediante una malla alámbrica. Se utiliza una ESP32-S3 con su coprocesador ULP RISC-V para las operaciones matemáticas y su procesador principal Xtensa para el dibujo y la comunicación con la pantalla.

El controlador implementado corresponde a una pantalla **OLED SSD1306 de 128 × 64 píxeles con interfaz I2C**. Aunque el enunciado solicita una LCD, el controlador del proyecto es OLED; la aceptación de esta variante debe confirmarse con el profesor.

## 2. Arquitectura y funcionamiento

```mermaid
flowchart TD
    A[CPU Xtensa: actualiza ángulos] --> B[Memoria RTC: solicitud y ángulos]
    B --> C[ULP RISC-V: seno y coseno por Taylor]
    C --> D[Rotación X, Y, Z y proyección]
    E[Rutinas ASM Q16.16] <--> C
    E <--> D
    D --> F[Memoria RTC: coordenadas y validez]
    F --> G[Xtensa: rasterización de aristas]
    G --> H[Buffer de 1024 bytes]
    H --> I[Pantalla SSD1306 por I2C]
```

- **Xtensa:** carga el binario ULP, incrementa los ángulos X/Y/Z en 2/3/1 grados por iteración y solicita un cuadro mediante `rtc_req_seq`. Espera la respuesta `rtc_resp_seq` y copia los ocho puntos proyectados.
- **ULP RISC-V:** ejecuta `calcular_cubo`, obtiene seno y coseno mediante series de Taylor, rota los vértices en orden X, Y, Z y calcula la perspectiva. Publica coordenadas y banderas de validez en memoria RTC.
- **Renderizado:** `mostrar_cubo` conecta los puntos válidos mediante Bresenham, dibuja marcadores de vértices y envía el buffer monocromático a la pantalla.

### Aritmética de punto fijo

Se usa Q16.16 con signo de 32 bits: 16 bits para la parte entera (incluido el signo) y 16 para la parte fraccionaria. La unidad se representa por 65536 y la resolución es 1/65536. El rango es −32768 a 32767.999984741 aproximadamente.

| Rutina en `ulp/ulp_math.S` | Operación |
|---|---|
| `rv_add` | Suma de enteros escalados |
| `rv_sub` | Resta de enteros escalados |
| `rv_mul` | Producto de 64 bits y desplazamiento de 16 bits |
| `rv_div` | Cociente escalado, con saturación y retorno cero si el divisor es cero |

Las funciones C `add`, `sub`, `mult` y `divide` delegan en las rutinas anteriores. Las aproximaciones trigonométricas y la geometría se organizan en C utilizando estas operaciones; no se afirma que todo el programa esté escrito en ensamblador.

La proyección emplea distancia de cámara 5, escala focal 54 y centro (64,32). Se descartan puntos con profundidad menor o igual a aproximadamente 0.1. El eje Y de pantalla se invierte para adaptarlo al origen superior izquierdo.

## 3. Organización del código

| Ruta | Función |
|---|---|
| `main/app_main.c` | Aplicación Xtensa y coordinación con ULP |
| `main/oled_ssd1306.c` | Controlador I2C de pantalla |
| `main/renderer_display.c` | Buffer, píxeles, líneas y vértices |
| `main/render_contract.h`, `ulp/render_contract.h` | Contrato de intercambio de resultados |
| `ulp/ulp_bridge.c` | Solicitudes y respuestas en memoria RTC |
| `ulp/geometry_fixed.c` | Modelo del cubo, rotación y perspectiva |
| `ulp/math_ops.c` | Puente a ensamblador y funciones trigonométricas |
| `ulp/ulp_math.S` | Operaciones aritméticas RV32 |
| `CMakeLists.txt`, `main/CMakeLists.txt` | Compilación ESP-IDF e integración del binario ULP |
| `sdkconfig` | Configuración ESP32-S3 y ULP RISC-V |
| `base_original/` | Código original de referencia, conservado por separado |
| `host_tests/`, `test_host.sh` | Prueba independiente de dibujo en PC |
| `docs/` | Documentación y esquema pendiente |
| `evidencias/` | Resultados de pruebas y espacio para fotos/video |

## 4. Requisitos y compilación

- Placa ESP32-S3, cable USB de datos y pantalla compatible con el controlador implementado.
- ESP-IDF 5.3.x recomendado (el registro original indica `v5.3.6-538-gdb32f7de636`).
- Herramientas Xtensa y RISC-V instaladas por ESP-IDF, CMake, Ninja y Python.

Abrir la terminal de ESP-IDF (en Windows, ESP-IDF PowerShell; en Linux, activar el entorno con `source ~/esp-idf/export.sh` si corresponde). Entrar a la raíz del repositorio, donde está `CMakeLists.txt`:

```sh
idf.py --version
idf.py build
```

Se conserva `sdkconfig` para no perder la configuración ULP. Si se requiere reconfigurar desde cero, usar `idf.py set-target esp32s3` y comprobar en `idf.py menuconfig` que el coprocesador ULP esté habilitado, que sea RISC-V y que la memoria reservada sea 8176 bytes, como en la configuración entregada.

## 5. Carga y ejecución

Conectar la placa y verificar el puerto serie real. Ejemplo para Windows:

```sh
idf.py -p COM5 flash monitor
```

Ejemplo para Linux:

```sh
idf.py -p /dev/ttyUSB0 flash monitor
```

Reemplazar el puerto por el correspondiente (puede ser `/dev/ttyACM0`). Para salir del monitor utilizar `Ctrl+]`.

Resultado esperado: el monitor informa la inicialización de la pantalla y la carga del ULP, y la pantalla muestra el cubo en rotación. Si aparece `Timeout en frame`, revisar la comunicación RTC/ULP; si la pantalla no responde, comprobar el módulo, dirección I2C y conexiones. Estos resultados físicos aún requieren evidencia.

## 6. Esquema de conexión con la pantalla

**Pendiente de incorporar el esquema definitivo y verificarlo con el hardware real.**

<!-- Insertar aquí la imagen cuando esté disponible:
![Esquema de conexiones](docs/esquema_conexiones.png)
-->

[Espacio reservado para el esquema y la tabla de conexiones](docs/conexiones.md).

## 7. Pruebas y evidencia

### Prueba de rasterización en PC

En Linux, WSL o un entorno con compilador `cc` y shell POSIX:

```sh
sh test_host.sh
```

Resultado obtenido al repetir la prueba:

```text
cubo_prueba.pbm creado; bytes no vacios=150
PRUEBA HOST SUPERADA
```

![Cubo generado en la prueba de dibujo](evidencias/cubo_prueba.png)

La prueba utiliza coordenadas estáticas; verifica que el dibujo no esté vacío, pero no verifica cálculos ULP, comunicación con la placa ni funcionamiento físico.

### Compilación del firmware

El ZIP original incluía un registro de compilación exitosa para ESP32-S3. Se conserva un extracto en [evidencias/compilacion_original.txt](evidencias/compilacion_original.txt). No se recompiló el firmware en el entorno de preparación de este repositorio.

### Evidencia física


#### Video de funcionamiento

En el siguiente video se muestra el funcionamiento
del cubo tridimensional en rotación, utilizando la
ESP32-S3, el coprocesador ULP RISC-V y la pantalla
OLED SSD1306.


https://github.com/user-attachments/assets/d136363f-7358-407b-a1be-6b19e318078f


## 8. Referencia académica

Enunciado del Proyecto 4, EL 3310 Diseño de Sistemas Digitales, II semestre 2026, TEC. El directorio `base_original/` conserva el código de referencia incluido en el proyecto recibido.
