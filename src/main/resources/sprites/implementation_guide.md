# Guía de Implementación de Spritesheets

## Estructura de Directorios
```
sprites/
  ├── characters/
  │   ├── cosmic_warrior/
  │   │   ├── spritesheet.png
  │   │   └── frames/
  │   ├── wind_ninja/
  │   │   ├── spritesheet.png
  │   │   └── frames/
  │   ├── storm_master/
  │   │   ├── spritesheet.png
  │   │   └── frames/
  │   ├── crystal_titan/
  │   │   ├── spritesheet.png
  │   │   └── frames/
  │   └── element_sage/
  │       ├── spritesheet.png
  │       └── frames/
  └── effects/
      ├── particles/
      ├── transitions/
      └── environmental/
```

## Convenciones de Nombres
1. Archivos de Spritesheet:
   - cosmic_warrior_spritesheet.png
   - wind_ninja_spritesheet.png
   - storm_master_spritesheet.png
   - crystal_titan_spritesheet.png
   - element_sage_spritesheet.png

2. Frames Individuales:
   - {character}_{animation}_{frame:02d}.png
   Ejemplo: cosmic_warrior_idle_01.png

## Proceso de Creación

### 1. Diseño Base
- Crear pose base del personaje
- Definir silueta característica
- Establecer proporciones consistentes
- Aplicar paleta de colores del personaje

### 2. Animaciones
Para cada animación:
1. **Idle (4 frames)**
   - Movimiento sutil y cíclico
   - Mantener centro de gravedad
   - Añadir efectos de partículas suaves

2. **Hover (6 frames)**
   - Reacción amigable al mouse
   - Transición suave de idle
   - Efectos de respuesta visual

3. **Selected (8 frames)**
   - Animación dramática de selección
   - Efectos de energía/poder
   - Pose característica del personaje

4. **Special (12 frames)**
   - Movimiento signature del personaje
   - Efectos visuales únicos
   - Transición completa de poder

### 3. Efectos Visuales
Para cada personaje:
- Partículas temáticas
- Auras y brillos
- Trazos de movimiento
- Efectos de impacto

## Detalles por Personaje

### Cosmic Warrior
- **Estilo**: Místico y etéreo
- **Efectos**: Estrellas y nebulosas
- **Movimientos**: Fluidos y gravitatorios

### Wind Ninja
- **Estilo**: Ágil y dinámico
- **Efectos**: Hojas y viento
- **Movimientos**: Rápidos y precisos

### Storm Master
- **Estilo**: Eléctrico y potente
- **Efectos**: Rayos y plasma
- **Movimientos**: Explosivos y energéticos

### Crystal Titan
- **Estilo**: Robusto y cristalino
- **Efectos**: Cristales y reflejos
- **Movimientos**: Fuertes y geométricos

### Element Sage
- **Estilo**: Equilibrado y armónico
- **Efectos**: Elementos fusionados
- **Movimientos**: Fluidos y cíclicos

## Consejos de Implementación

1. **Consistencia Visual**
   - Mantener grosor de líneas
   - Usar sombras coherentes
   - Conservar paleta de colores

2. **Optimización**
   - Comprimir PNGs
   - Eliminar píxeles transparentes innecesarios
   - Mantener tamaño de archivo eficiente

3. **Animación**
   - Usar keyframes principales
   - Suavizar transiciones
   - Mantener timing consistente

4. **Efectos**
   - Separar efectos en capas
   - Usar partículas modulares
   - Escalar efectos apropiadamente

5. **Testing**
   - Probar en diferentes fondos
   - Verificar legibilidad
   - Comprobar fluidez de animaciones

## Herramientas Recomendadas
- Adobe Photoshop/Illustrator
- Aseprite
- Spine
- DragonBones
- Adobe Animate

## Lista de Verificación Final
- [ ] Dimensiones correctas (512x512)
- [ ] Paleta de colores adherida
- [ ] Animaciones completas
- [ ] Efectos implementados
- [ ] Optimización realizada
- [ ] Pruebas completadas