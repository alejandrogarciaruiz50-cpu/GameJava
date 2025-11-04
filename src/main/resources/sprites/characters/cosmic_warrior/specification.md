# Cosmic Warrior (Zen) - Especificaciones de Spritesheet

## Dimensiones del Personaje
- Frame: 128x128 píxeles
- Área de colisión: 64x96 píxeles
- Punto de pivote: Centro inferior

## Paleta de Colores Principal
- Primario: Azul cósmico (#1E90FF)
  - Aura interior
  - Detalles de armadura
- Secundario: Púrpura estelar (#9370DB)
  - Vestimenta
  - Efectos de energía
- Acento: Dorado celestial (#FFD700)
  - Detalles místicos
  - Símbolos sagrados

## Elementos Característicos
- Corona de energía cósmica
- Símbolos estelares flotantes
- Capa etérea con efecto de estrellas
- Armadura con grabados celestiales

## Animaciones Frame por Frame

### 1. Idle Animation (4 frames)
```
Frame 1:
- Postura base meditativa
- Aura suave pulsante
- Ojos cerrados
- Símbolos tenues

Frame 2:
- Levitación ligera
- Aura expandiéndose
- Capa ondeando suavemente
- Símbolos rotando

Frame 3:
- Punto máximo de levitación
- Aura brillante
- Símbolos brillando
- Efecto de partículas máximo

Frame 4:
- Descenso suave
- Aura contrayéndose
- Retorno a posición base
- Efecto de estela
```

### 2. Hover Animation (6 frames)
```
Frame 1:
- Apertura de ojos
- Intensificación de aura
- Inicio de transformación

Frame 2:
- Elevación ligera
- Expansión de energía
- Símbolos activándose

Frame 3:
- Posición flotante
- Corona energética formándose
- Partículas orbitando

Frame 4:
- Máxima elevación
- Aura completamente expandida
- Símbolos brillantes

Frame 5:
- Estabilización en el aire
- Efectos de luz pulsantes
- Patrones geométricos

Frame 6:
- Pose final serena
- Equilibrio perfecto
- Aura estable
```

### 3. Selected Animation (8 frames)
```
Frame 1-2:
- Concentración de poder
- Aura intensificándose
- Símbolos convergiendo

Frame 3-4:
- Explosión de energía
- Transformación visual
- Patrones sagrados manifestándose

Frame 5-6:
- Manifestación de poder
- Efectos de luz máximos
- Armadura brillante

Frame 7-8:
- Pose final majestuosa
- Aura máxima
- Efectos celestiales completos
```

### 4. Special Animation (12 frames)
```
Frame 1-3:
- Secuencia de sellos místicos
- Energía acumulándose
- Símbolos activándose

Frame 4-6:
- Portales estelares abriéndose
- Poder cósmico fluyendo
- Transformación progresiva

Frame 7-9:
- Manifestación suprema
- Fusión con energía cósmica
- Efectos dimensionales

Frame 10-12:
- Explosión de poder final
- Forma ascendida completa
- Retorno gradual
```

## Efectos Especiales
1. Aura Cósmica
   - Gradiente del centro hacia afuera
   - Partículas estelares
   - Ondulaciones de energía

2. Símbolos Místicos
   - Runas flotantes
   - Geometría sagrada
   - Trazos de luz

3. Efectos de Partículas
   - Estrellas diminutas
   - Rastros de energía
   - Destellos de luz

4. Efectos de Transformación
   - Distorsión espacial
   - Ondas de energía
   - Explosiones de luz

## Detalles de Implementación

### Capa Base
- Contornos definidos
- Sombreado suave
- Detalles de armadura

### Capa de Efectos
- Partículas y brillos
- Auras y resplandores
- Efectos atmosféricos

### Capa de Transformación
- Distorsiones
- Cambios de forma
- Efectos especiales

## Notas Técnicas
- Usar anti-aliasing
- Mantener consistencia en iluminación
- Preservar punto de pivote
- Optimizar para rendimiento