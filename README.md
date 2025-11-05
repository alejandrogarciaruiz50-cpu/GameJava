# Battle Scene Game

Un juego de combate por escenas implementado en Java 21, utilizando JavaFX para gráficos y efectos visuales avanzados.

## Características

- Motor de juego personalizado
- Sistema de escenarios dinámicos con efectos especiales
- Sistema de progresión de jugador
- Efectos visuales y partículas
- Animaciones fluidas
- Sistema de combate interactivo
- Modos de juego múltiples

## Requisitos del Sistema

- Java 21 o superior (OpenJDK o Oracle JDK)
- Maven 3.9.x o superior
- JavaFX 21.0.1 (incluido en las dependencias)
- Sistema operativo: Windows/Linux/MacOS

## Instalación

1. Clona el repositorio:
```bash
git clone https://github.com/alejandrogarciaruiz50-cpu/GameJava.git
```

2. Navega al directorio del proyecto:
```bash
cd GameJava
```

3. Compila el proyecto con Maven:
```bash
mvn clean compile package
```

## Ejecución

Hay varias formas de ejecutar el juego:

### Usando Maven
```bash
mvn javafx:run
```

### Usando el script launcher
```bash
launcher-auto.bat    # Para Windows
```

### Modo Texto (Para pruebas)
```bash
mvn compile exec:java -Dexec.mainClass="com.innovacab.game.scene.SimpleGameDemo"
```

## Estructura del Proyecto

- `src/main/java/` - Código fuente Java
  - `com.innovacab.game` - Clases principales del juego
  - `com.innovacab.game.scene` - Sistema de escenas
  - `com.innovacab.dialogue` - Sistema de diálogos
- `src/main/resources/` - Recursos del juego
  - `audio/` - Efectos de sonido y música
  - `sprites/` - Gráficos y animaciones
- `cpp_version/` - Versión C++ del motor del juego (en desarrollo)

## Escenarios Disponibles

1. Cyberpunk City
   - Iluminación neón aumentada (x1.2)
   - Gravedad normal

2. Ancient Dojo
   - Viento suave (0.5)
   - Iluminación tenue (0.9)

3. Space Station
   - Gravedad reducida (0.6)
   - Iluminación espacial (1.1)

4. Crystal Cavern
   - Reflejos cristalinos (1.3)
   - Sin efectos climáticos

5. Destroyed City
   - Viento fuerte (0.8)
   - Efectos de tormenta (0.6)

## Sistema de Rangos

- ROOKIE - Nivel inicial
- VETERAN - Requiere 30+ partidas, 40% victorias
- ELITE - Requiere 40+ partidas, 50% victorias
- MASTER - Requiere 50+ partidas, 60% victorias
- LEGENDARY - Requiere 100+ partidas, 70% victorias

## Desarrollo

El proyecto utiliza:
- Maven para gestión de dependencias y construcción
- JavaFX para la interfaz gráfica
- Sistema de efectos visuales personalizado
- Sistema de física básico
- Gestor de recursos optimizado

## Licencia

Este proyecto está bajo la Licencia MIT. Ver el archivo `LICENSE` para más detalles.

## Contribuir

1. Fork el proyecto
2. Crea tu rama de características (`git checkout -b feature/AmazingFeature`)
3. Commit tus cambios (`git commit -m 'Add some AmazingFeature'`)
4. Push a la rama (`git push origin feature/AmazingFeature`)
5. Abre un Pull Request

## Contacto

Alejandro García - [@alejandrogarciaruiz50-cpu](https://github.com/alejandrogarciaruiz50-cpu)

Link del Proyecto: [https://github.com/alejandrogarciaruiz50-cpu/GameJava](https://github.com/alejandrogarciaruiz50-cpu/GameJava)