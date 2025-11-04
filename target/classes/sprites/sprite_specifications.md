# Especificaciones de Spritesheets

## Estructura General
- Tamaño de frame: 128x128 píxeles
- Resolución: 32 bits con canal alfa
- Formato: PNG transparente
- Dimensiones totales: 512x512 píxeles (4x4 grid)

## Organización del Spritesheet
Cada spritesheet está organizado en 4 filas, cada una con una animación específica:
1. Idle (Reposo)
2. Hover (Interacción)
3. Selected (Seleccionado)
4. Special (Especial)

## Cosmic Warrior (Zen)
### Paleta de Colores
- Principal: Azul cósmico (#1E90FF)
- Secundario: Púrpura estelar (#9370DB)
- Acentos: Dorado celestial (#FFD700)

### Animaciones
1. **Idle**: Meditación flotante con aura pulsante
   - Frames 1-4: Levitación suave con partículas estelares
   
2. **Hover**: Manifestación de poder cósmico
   - Frames 1-6: Expansión de aura con símbolos místicos
   
3. **Selected**: Despertar espiritual
   - Frames 1-8: Transformación con explosión de energía cósmica
   
4. **Special**: Invocación celestial
   - Frames 1-12: Ritual de invocación con portales estelares

## Wind Ninja (Kaze)
### Paleta de Colores
- Principal: Verde jade (#00A86B)
- Secundario: Gris tormenta (#708090)
- Acentos: Blanco viento (#F0FFFF)

### Animaciones
1. **Idle**: Postura de sigilo con hojas danzantes
   - Frames 1-4: Movimiento fluido con efectos de viento
   
2. **Hover**: Técnica de camuflaje
   - Frames 1-6: Desvanecimiento parcial con remolino de hojas
   
3. **Selected**: Manifestación ninja
   - Frames 1-8: Aparición dramática con torbellino
   
4. **Special**: Danza de las mil hojas
   - Frames 1-12: Secuencia de sellos manuales con tormenta de hojas

## Storm Master
### Paleta de Colores
- Principal: Azul eléctrico (#00FFFF)
- Secundario: Gris tormenta (#4682B4)
- Acentos: Amarillo rayo (#FFD700)

### Animaciones
1. **Idle**: Fluctuación electromagnética
   - Frames 1-4: Electricidad estática constante
   
2. **Hover**: Campo de plasma
   - Frames 1-6: Intensificación de aura eléctrica
   
3. **Selected**: Sobrecarga de poder
   - Frames 1-8: Transformación con rayos circundantes
   
4. **Special**: Tormenta perfecta
   - Frames 1-12: Invocación de tormenta eléctrica masiva

## Crystal Titan (Atlas)
### Paleta de Colores
- Principal: Azul cristal (#B0E0E6)
- Secundario: Gris acero (#708090)
- Acentos: Blanco diamante (#E6E6FA)

### Animaciones
1. **Idle**: Postura imponente con cristales orbitantes
   - Frames 1-4: Respiración profunda con destellos cristalinos
   
2. **Hover**: Resonancia cristalina
   - Frames 1-6: Vibración armónica de cristales
   
3. **Selected**: Armadura cristalina
   - Frames 1-8: Formación de armadura con geometría sagrada
   
4. **Special**: Erupción de cristal
   - Frames 1-12: Transformación completa con explosión cristalina

## Element Sage (Kirin)
### Paleta de Colores
- Principal: Rojo fuego (#FF4500)
- Secundario: Verde naturaleza (#228B22)
- Acentos: Azul agua (#1E90FF)

### Animaciones
1. **Idle**: Ciclo elemental
   - Frames 1-4: Rotación suave de elementos
   
2. **Hover**: Armonía elemental
   - Frames 1-6: Danza de elementos alrededor
   
3. **Selected**: Despertar elemental
   - Frames 1-8: Fusión de elementos con efectos dramáticos
   
4. **Special**: Convergencia elemental
   - Frames 1-12: Ritual de unificación elemental

## Detalles Técnicos Adicionales
- Usar anti-aliasing para bordes suaves
- Incluir efectos de partículas para enfatizar movimientos
- Mantener consistencia en el estilo de sombreado
- Usar keyframes para transiciones fluidas
- Implementar efectos de iluminación dinámica
- Mantener siluetas reconocibles en todas las animaciones

## Requerimientos de Archivos
Cada personaje debe tener su propio spritesheet:
- cosmic_warrior_spritesheet.png
- wind_ninja_spritesheet.png
- storm_master_spritesheet.png
- crystal_titan_spritesheet.png
- element_sage_spritesheet.png

## Notas de Implementación
- Cada frame debe tener un punto de pivote consistente
- Mantener la coherencia visual entre animaciones
- Incluir frames de anticipación y recuperación
- Usar smearing para movimientos rápidos
- Mantener la legibilidad a diferentes escalas