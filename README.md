# Arduino_ESP_Smarthome_IoT
IoT Home Automation & Telemetry System. Real-time data ingestion and light regulation using ESP32/Arduino integrated with Supabase (PostgreSQL) for dynamic intensity adjustment based on user patterns.

# 🏠 Arquitectura de Datos y Telemetría IoT: Smart Home 

Este proyecto documenta el diseño e implementación de un flujo de datos (pipeline) de extremo a extremo en tiempo real. A través de la integración de hardware IoT y bases de datos relacionales en la nube, el sistema captura variables físicas del entorno para tomar decisiones automatizadas basadas en datos.

El caso de uso principal implementado es la **regulación lumínica inteligente**, donde el sistema ajusta dinámicamente la intensidad de la luz basándose en patrones horarios y la actividad específica del usuario.

## 🛠️ Stack Tecnológico y Arquitectura
* **Hardware & Edge Computing:** Microcontroladores ESP32 y Arduino (C/C++).
* **Base de Datos & Backend:** Supabase (PostgreSQL), APIs REST.
* **Protocolos de Comunicación:** Wi-Fi, HTTP/HTTPS.

## ⚙️ Fases del Proyecto y Flujo del Dato

El proyecto está estructurado para demostrar capacidades de captura, persistencia y uso de datos en tiempo real:

### 1. Captura e Ingesta Continua (Telemetría)
* Lectura precisa de variables físicas del entorno utilizando sensores acoplados a placas Arduino y ESP32.
* Programación de la lógica de envío de datos estructurados (JSON/Payloads) desde el dispositivo físico hacia la nube, manejando la latencia y la estabilidad de la conexión.

### 2. Persistencia y Estructuración (Cloud Database)
* Integración del hardware con **Supabase**, estableciendo una base de datos relacional (PostgreSQL) robusta.
* Diseño del esquema de la base de datos para garantizar una ingesta limpia, continua y escalable, preparada para futuras consultas analíticas e histórico de consumos.

### 3. Automatización Basada en Datos
* Desarrollo de algoritmos de control que consultan la base de datos en tiempo real.
* Ejecución de reglas de negocio que determinan la iluminación óptima requerida, logrando un entorno adaptable que responde de forma autónoma a los datos capturados.

## 📂 Estructura del Repositorio
* `src/`: Código fuente en C/C++ cargado en los microcontroladores (Arduino/ESP32).
* `database/`: Scripts SQL utilizados para la creación de tablas y políticas de seguridad (RLS) en Supabase.
* `docs/`: Diagramas de arquitectura del sistema y esquemas de conexión electrónica.

