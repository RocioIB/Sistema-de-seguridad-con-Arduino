# 🔐 Sistema de Seguridad con Arduino

Sistema de seguridad desarrollado con **Arduino UNO** que permite activar y desactivar una alarma mediante una contraseña ingresada desde un teclado matricial. El sistema utiliza un sensor de movimiento PIR para detectar presencia y genera alertas visuales y sonoras mediante LEDs, un buzzer y un display LCD.

## 📋 Descripción

Este proyecto simula el funcionamiento de una alarma doméstica. Una vez activado el sistema, el sensor PIR monitorea constantemente el área protegida. Si detecta movimiento, el sistema activa una alarma sonora y muestra un mensaje de advertencia en la pantalla LCD.

La activación y desactivación únicamente puede realizarse ingresando la contraseña correcta desde el teclado matricial.

---

## ✨ Características

- Activación mediante contraseña.
- Desactivación mediante contraseña.
- Detección de movimiento con sensor PIR.
- Cuenta regresiva antes de activar la alarma.
- Indicadores visuales mediante LEDs.
- Alarma sonora utilizando un buzzer.
- Mensajes informativos en pantalla LCD 20x4 con interfaz I2C.
- Manejo de contraseñas incorrectas.

---

## 🛠 Componentes utilizados

| Cantidad | Componente |
|----------:|------------|
| 1 | Arduino UNO |
| 1 | Teclado matricial 4x4 |
| 1 | Sensor PIR |
| 1 | Display LCD 20x4 |
| 1 | Adaptador I2C |
| 1 | Buzzer de 5V |
| 1 | Transistor BC548 |
| 2 | LEDs (Rojo y Azul) |
| 2 | Resistencias de 330 Ω |
| 1 | Resistencia de 1 kΩ |
| 1 | Protoboard |
| - | Cables Dupont |

---

## ⚙ Funcionamiento

1. El sistema inicia mostrando un mensaje en el LCD.
2. El usuario ingresa la contraseña.
3. Si la contraseña es correcta:
   - Se inicia una cuenta regresiva de 10 segundos.
   - El sistema queda armado.
4. Mientras está armado:
   - El sensor PIR monitorea continuamente el movimiento.
5. Si se detecta movimiento:
   - Se activa el buzzer.
   - Se enciende el LED rojo.
   - El LCD muestra un mensaje de alerta.
6. Para desactivar la alarma se debe ingresar nuevamente la contraseña correcta.

---

## 🔒 Contraseña predeterminada

```
1105
```

Puede modificarse directamente en el código fuente.

---

## 📚 Librerías necesarias

Instalar desde el Administrador de Librerías del Arduino IDE:

- Keypad
- Password
- LiquidCrystal_I2C

---

## 📖 Asignatura

**Sistemas Embebidos**

Instituto Tecnológico Superior de Irapuato

---

## 📄 Licencia

Proyecto desarrollado con fines académicos.
