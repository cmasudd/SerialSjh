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

## Licencia

Este proyecto está bajo la licencia [Creative Commons Attribution-NonCommercial 4.0 International (CC BY-NC 4.0)](LICENSE).

---
*Desarrollado por Alejandro Rebolledo (arebolledo@udd.cl)*
