# Storm Master - Especificaciones de Spritesheet

## Dimensiones del Personaje
- Frame: 128x128 píxeles
- Área de colisión: 56x96 píxeles
- Punto de pivote: Centro inferior

## Paleta de Colores Principal
- Primario: Azul eléctrico (#00FFFF)
  - Rayos y descargas
  - Efectos eléctricos
- Secundario: Gris tormenta (#4682B4)
  - Armadura conductiva
  - Nubes de tormenta
- Acento: Amarillo rayo (#FFD700)
  - Destellos de energía
  - Impactos eléctricos

## Elementos Característicos
- Corona de rayos
- Armadura con conductores
- Campos electromagnéticos visibles
- Descargas eléctricas constantes

## Animaciones Frame por Frame

### 1. Idle Animation (4 frames)
```
Frame 1:
- Postura electrificada
- Arcos de energía pequeños
- Campos electromagnéticos visibles
- Destello suave constante

Frame 2:
- Energía pulsante
- Rayos orbitantes
- Intensificación de campo
- Partículas eléctricas

Frame 3:
- Máxima carga eléctrica
- Corona de rayos activa
- Campo electromagnético brillante
- Descargas intensas

Frame 4:
- Retorno a estado base
- Estabilización de energía
- Rayos disipándose
- Pulso electromagnético
```

### 2. Hover Animation (6 frames)
```
Frame 1:
- Activación de poder
- Incremento de energía
- Rayos formándose

Frame 2:
- Campo eléctrico visible
- Corona intensificándose
- Descargas aumentando

Frame 3:
- Levitación electromagnética
- Rayos conectando
- Partículas ionizadas

Frame 4:
- Máxima intensidad eléctrica
- Tormenta localizada
- Campos de plasma

Frame 5:
- Estabilización de poder
- Rayos controlados
- Aura eléctrica

Frame 6:
- Pose electromagnética
- Energía equilibrada
- Corona estable
```

### 3. Selected Animation (8 frames)
```
Frame 1-2:
- Acumulación de carga
- Campos intensificándose
- Rayos convergiendo

Frame 3-4:
- Transformación eléctrica
- Explosión de energía
- Tormenta personal

Frame 5-6:
- Forma suprema
- Descargas masivas
- Campo máximo

Frame 7-8:
- Pose final electrificada
- Tormenta perfecta
- Rayos orbitantes
```

### 4. Special Animation (12 frames)
```
Frame 1-3:
- Canalización de tormenta
- Campos formándose
- Energía acumulándose

Frame 4-6:
- Núcleo eléctrico activo
- Transformación energética
- Rayos supremos

Frame 7-9:
- Descarga masiva
- Tormenta perfecta
- Campos máximos

Frame 10-12:
- Explosión electromagnética
- Forma final
- Estabilización gradual
```

## Efectos Especiales
1. Efectos Eléctricos
   - Rayos ramificados
   - Arcos voltaicos
   - Campos de plasma

2. Efectos de Campo
   - Distorsiones electromagnéticas
   - Ondas de energía
   - Partículas ionizadas

3. Efectos de Tormenta
   - Nubes eléctricas
   - Relámpagos
   - Coronas de rayos

4. Efectos de Transformación
   - Explosiones de energía
   - Campos de fuerza
   - Ondas electromagnéticas

## Detalles de Implementación

### Capa Base
- Diseño de armadura conductiva
- Detalles energéticos
- Elementos de tormenta

### Capa de Efectos
- Rayos y descargas
- Campos electromagnéticos
- Partículas eléctricas

### Capa de Transformación
- Efectos de energía
- Distorsiones eléctricas
- Explosiones de poder

## Notas Técnicas
- Mantener coherencia en efectos eléctricos
- Optimizar efectos de partículas
- Priorizar claridad visual
- Equilibrar intensidad de efectos