# Lectura de Sensor de Gas NDIR SJH-100 con ESP32

Este proyecto contiene el código Arduino para interactuar con un sensor de gas infrarrojo no dispersivo (NDIR) modelo SJH-100 para la detección de metano (CH4) utilizando un microcontrolador ESP32.

El código demuestra cómo:
- Establecer comunicación serial con el sensor.
- Solicitar y recibir mediciones de concentración de gas.
- Obtener datos adicionales como el estado del sensor, la versión del software y el número de serie.
- Interpretar los bytes de estado para diagnosticar la condición del sensor.

## Cómo Usar

### Hardware
- Un microcontrolador ESP32.
- Un sensor de gas NDIR SJH-100.
- Cables para las conexiones.

### Conexiones
Conecta el sensor al ESP32 de la siguiente manera:
- **Pin RX del Sensor** -> **Pin 19 del ESP32** (Definido como `SENSOR_TX_PIN`)
- **Pin TX del Sensor** -> **Pin 18 del ESP32** (Definido como `SENSOR_RX_PIN`)
- **VCC del Sensor** -> **5V del ESP32**
- **GND del Sensor** -> **GND del ESP32**

### Software
1. Abre el archivo `SerialSjh.ino` en el IDE de Arduino o en un editor compatible como VS Code con la extensión de Arduino.
2. Asegúrate de tener seleccionado el modelo de tu placa ESP32 y el puerto COM correcto.
3. Sube el código a tu ESP32.
4. Abre el Monitor Serie a una velocidad de **115200 baudios** para ver los datos.

Al iniciar, el programa mostrará la versión del software y el número de serie del sensor. Luego, cada 5 segundos, imprimirá la concentración de metano y un reporte detallado del estado del sensor.


## Licenciamiento propuesto — en revisión

El esquema descrito en
[`LICENCIAMIENTO_PROPUESTO.md`](LICENCIAMIENTO_PROPUESTO.md) es una **propuesta
en revisión**. Todavía no constituye una política institucional aprobada ni una
concesión definitiva de licencia. Debe ser validado por las unidades jurídica
y de transferencia tecnológica de la Universidad del Desarrollo antes de su
adopción.

El archivo [`LICENSE`](LICENSE) existente (CC BY-NC 4.0) no se modifica y sigue
vigente mientras la revisión no concluya.

Mientras esa revisión no termine, no debe asumirse que los logos, marcas,
código, documentación o datos de este repositorio pueden reutilizarse bajo las
licencias propuestas.

**Aviso de uso:** los diseños, prototipos, software y firmware de este proyecto
se proporcionan tal como están y sin garantía, conforme a la licencia
aplicable. Su publicación no constituye certificación de seguridad,
rendimiento ni idoneidad para un uso particular. Quien fabrique, modifique,
integre u opere estos materiales fuera de una actividad expresamente
supervisada por C+/UDD debe realizar su propia evaluación técnica, de
seguridad y regulatoria. Este aviso no agrega restricciones a los derechos
concedidos por la licencia abierta.
