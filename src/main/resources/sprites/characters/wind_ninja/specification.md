# Wind Ninja (Kaze) - Especificaciones de Spritesheet

## Dimensiones del Personaje
- Frame: 128x128 píxeles
- Área de colisión: 48x96 píxeles
- Punto de pivote: Centro inferior

## Paleta de Colores Principal
- Primario: Verde jade (#00A86B)
  - Vestimenta ninja
  - Efectos de viento
- Secundario: Gris tormenta (#708090)
  - Armadura ligera
  - Detalles metálicos
- Acento: Blanco viento (#F0FFFF)
  - Efectos de aire
  - Destellos de movimiento

## Elementos Característicos
- Bufanda ondeante al viento
- Sellos ninja en la vestimenta
- Hojas y pétalos flotantes
- Rastros de movimiento

## Animaciones Frame por Frame

### 1. Idle Animation (4 frames)
```
Frame 1:
- Postura ninja relajada
- Bufanda ondulando suavemente
- Hojas flotando cerca
- Efecto de viento sutil

Frame 2:
- Ligero movimiento de brazos
- Bufanda en movimiento
- Círculo de hojas formándose
- Brillo de sellos ninja

Frame 3:
- Posición de alerta
- Máximo movimiento de bufanda
- Hojas en espiral
- Sellos brillando

Frame 4:
- Retorno a posición base
- Efecto de viento disipándose
- Hojas dispersándose
- Brillo tenue de sellos
```

### 2. Hover Animation (6 frames)
```
Frame 1:
- Inicio de técnica de sigilo
- Viento reuniéndose
- Hojas convergiendo

Frame 2:
- Desvanecimiento parcial
- Torbellino formándose
- Sellos activándose

Frame 3:
- Semi-transparente
- Viento intenso
- Hojas en círculo

Frame 4:
- Reaparición gradual
- Viento en espiral
- Efectos de velocidad

Frame 5:
- Pose ninja dinámica
- Torbellino de hojas
- Sellos brillantes

Frame 6:
- Posición final sigilosa
- Viento estabilizado
- Aura de velocidad
```

### 3. Selected Animation (8 frames)
```
Frame 1-2:
- Concentración de chakra
- Formación de sellos
- Viento reuniéndose

Frame 3-4:
- Técnica ninja activada
- Torbellino envolvente
- Hojas danzantes

Frame 5-6:
- Transformación veloz
- Efecto de multiplicación
- Rastros de movimiento

Frame 7-8:
- Pose final dramática
- Ventisca completa
- Máximo poder ninja
```

### 4. Special Animation (12 frames)
```
Frame 1-3:
- Secuencia de sellos ninja
- Chakra visible
- Viento acumulándose

Frame 4-6:
- Técnica suprema iniciando
- Tormenta de hojas
- Clones de sombra

Frame 7-9:
- Ejecución de técnica
- Tifón de viento
- Multiplicación máxima

Frame 10-12:
- Culminación de técnica
- Explosión de viento
- Desaparición elegante
```

## Efectos Especiales
1. Efectos de Viento
   - Líneas de flujo de aire
   - Remolinos y espirales
   - Hojas y pétalos

2. Técnicas Ninja
   - Sellos brillantes
   - Rastros de chakra
   - Efectos de clonación

3. Efectos de Velocidad
   - Estelas de movimiento
   - Desvanecimientos
   - Rastros de energía

4. Efectos Ambientales
   - Partículas de viento
   - Hojas flotantes
   - Destellos de chakra

## Detalles de Implementación

### Capa Base
- Silueta ágil y dinámica
- Vestimenta ninja detallada
- Accesorios característicos

### Capa de Efectos
- Efectos de viento
- Partículas y hojas
- Destellos de chakra

### Capa de Técnicas
- Sellos ninja
- Clones y multiplicaciones
- Efectos especiales

## Notas Técnicas
- Enfatizar fluidez de movimiento
- Mantener claridad visual
- Optimizar partículas
- Priorizar velocidad de animación