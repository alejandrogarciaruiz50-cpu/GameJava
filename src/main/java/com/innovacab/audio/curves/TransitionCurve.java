package com.innovacab.audio.curves;

/**
 * Define una curva de transición para efectos de sonido y música
 */
public interface TransitionCurve {
    /**
     * Calcula el valor interpolado en un punto dado de la curva
     * @param progress Valor entre 0.0 y 1.0 que representa el progreso de la transición
     * @return Valor interpolado según la curva
     */
    double interpolate(double progress);
}