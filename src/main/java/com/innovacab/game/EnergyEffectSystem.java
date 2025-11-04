package com.innovacab.game;

import javafx.scene.canvas.GraphicsContext;
import javafx.scene.effect.BlendMode;
import javafx.scene.effect.ColorAdjust;
import javafx.scene.effect.GaussianBlur;
import javafx.scene.paint.Color;
import javafx.scene.paint.CycleMethod;
import javafx.scene.paint.LinearGradient;
import javafx.scene.paint.Stop;

/**
 * Sistema de efectos visuales para los personajes
 */
public class EnergyEffectSystem {
    private final ResourceManager resourceManager;
    
    public EnergyEffectSystem() {
        resourceManager = ResourceManager.getInstance();
    }
    
    /**
     * Crea el efecto de aura para Cosmic Warrior
     */
    public void drawCosmicAura(GraphicsContext gc, double x, double y, double scale, double time) {
        // Efecto de nebulosa cósmica
        gc.save();
        gc.setGlobalBlendMode(BlendMode.SCREEN);
        
        // Gradiente para el aura cósmica
        Stop[] stops = new Stop[] {
            new Stop(0, Color.TRANSPARENT),
            new Stop(0.4, Color.web("#1E90FF", 0.3)),
            new Stop(0.6, Color.web("#9370DB", 0.4)),
            new Stop(1, Color.TRANSPARENT)
        };
        
        LinearGradient gradient = new LinearGradient(
            0, 0, 1, 1, true, CycleMethod.NO_CYCLE, stops
        );
        
        gc.setFill(gradient);
        
        // Animar el aura
        double size = 150 * scale;
        double offset = Math.sin(time * 2) * 5;
        
        gc.setEffect(new GaussianBlur(20));
        gc.fillOval(x - size/2 + offset, y - size/2, size, size);
        
        // Partículas estelares
        drawStarParticles(gc, x, y, scale, time);
        
        gc.restore();
    }
    
    /**
     * Crea el efecto de viento para Wind Ninja
     */
    public void drawWindEffect(GraphicsContext gc, double x, double y, double scale, double time) {
        gc.save();
        gc.setGlobalBlendMode(BlendMode.SOFT_LIGHT);
        
        // Efecto de viento circular
        Stop[] stops = new Stop[] {
            new Stop(0, Color.TRANSPARENT),
            new Stop(0.3, Color.web("#00A86B", 0.2)),
            new Stop(0.7, Color.web("#F0FFFF", 0.3)),
            new Stop(1, Color.TRANSPARENT)
        };
        
        // Animar el viento
        double angle = time * 100;
        double size = 120 * scale;
        
        for (int i = 0; i < 3; i++) {
            double rotatedAngle = angle + (i * 120);
            double offsetX = Math.cos(Math.toRadians(rotatedAngle)) * 20;
            double offsetY = Math.sin(Math.toRadians(rotatedAngle)) * 20;
            
            gc.setEffect(new GaussianBlur(10));
            gc.setStroke(Color.web("#00A86B", 0.3));
            gc.setLineWidth(3);
            gc.strokeArc(
                x - size/2 + offsetX,
                y - size/2 + offsetY,
                size, size,
                rotatedAngle,
                120,
                javafx.scene.shape.ArcType.OPEN
            );
        }
        
        gc.restore();
    }
    
    /**
     * Crea el efecto eléctrico para Storm Master
     */
    public void drawLightningEffect(GraphicsContext gc, double x, double y, double scale, double time) {
        gc.save();
        gc.setGlobalBlendMode(BlendMode.ADD);
        
        // Efecto de electricidad
        double size = 100 * scale;
        
        for (int i = 0; i < 4; i++) {
            double angle = (time * 180 + i * 90) % 360;
            double radius = 30 * scale;
            
            // Punto de origen del rayo
            double startX = x + Math.cos(Math.toRadians(angle)) * radius;
            double startY = y + Math.sin(Math.toRadians(angle)) * radius;
            
            // Punto final del rayo
            double endX = x + Math.cos(Math.toRadians(angle + 180)) * radius;
            double endY = y + Math.sin(Math.toRadians(angle + 180)) * radius;
            
            // Dibujar rayo
            gc.setStroke(Color.web("#00FFFF", 0.8));
            gc.setLineWidth(2);
            
            // Zigzag del rayo
            double[] xPoints = new double[6];
            double[] yPoints = new double[6];
            
            xPoints[0] = startX;
            yPoints[0] = startY;
            
            for (int j = 1; j < 5; j++) {
                double progress = j / 5.0;
                double offset = Math.sin(time * 10 + j) * 10 * scale;
                
                xPoints[j] = startX + (endX - startX) * progress + offset;
                yPoints[j] = startY + (endY - startY) * progress + offset;
            }
            
            xPoints[5] = endX;
            yPoints[5] = endY;
            
            // Efecto de brillo
            gc.setEffect(new GaussianBlur(2));
            gc.strokePolyline(xPoints, yPoints, 6);
            
            // Núcleo del rayo
            gc.setStroke(Color.WHITE);
            gc.setLineWidth(1);
            gc.setEffect(new GaussianBlur(0));
            gc.strokePolyline(xPoints, yPoints, 6);
        }
        
        gc.restore();
    }
    
    /**
     * Crea el efecto cristalino para Crystal Titan
     */
    public void drawCrystalEffect(GraphicsContext gc, double x, double y, double scale, double time) {
        gc.save();
        gc.setGlobalBlendMode(BlendMode.OVERLAY);
        
        // Efecto de cristales flotantes
        int numCrystals = 6;
        double baseSize = 30 * scale;
        
        for (int i = 0; i < numCrystals; i++) {
            double angle = (360.0 / numCrystals * i + time * 30) % 360;
            double radius = 40 * scale;
            
            double crystalX = x + Math.cos(Math.toRadians(angle)) * radius;
            double crystalY = y + Math.sin(Math.toRadians(angle)) * radius;
            
            // Tamaño variable del cristal
            double crystalSize = baseSize * (0.8 + Math.sin(time * 2 + i) * 0.2);
            
            // Dibujar cristal
            drawCrystalShape(gc, crystalX, crystalY, crystalSize, angle);
        }
        
        gc.restore();
    }
    
    /**
     * Crea el efecto elemental para Element Sage
     */
    public void drawElementalEffect(GraphicsContext gc, double x, double y, double scale, double time) {
        gc.save();
        gc.setGlobalBlendMode(BlendMode.SOFT_LIGHT);
        
        // Efectos elementales orbitando
        double baseRadius = 50 * scale;
        
        // Fuego
        drawElementalOrb(gc, x, y, baseRadius, time, "#FF4500", 0);
        // Agua
        drawElementalOrb(gc, x, y, baseRadius, time, "#1E90FF", 90);
        // Tierra
        drawElementalOrb(gc, x, y, baseRadius, time, "#228B22", 180);
        // Aire
        drawElementalOrb(gc, x, y, baseRadius, time, "#F0FFFF", 270);
        
        gc.restore();
    }
    
    private void drawStarParticles(GraphicsContext gc, double x, double y, double scale, double time) {
        int numStars = 12;
        double radius = 60 * scale;
        
        gc.setGlobalBlendMode(BlendMode.ADD);
        
        for (int i = 0; i < numStars; i++) {
            double angle = (360.0 / numStars * i + time * 50) % 360;
            double starX = x + Math.cos(Math.toRadians(angle)) * radius;
            double starY = y + Math.sin(Math.toRadians(angle)) * radius;
            
            // Tamaño pulsante de la estrella
            double starSize = 3 * scale * (0.5 + Math.sin(time * 4 + i) * 0.5);
            
            gc.setFill(Color.web("#FFD700", 0.8));
            gc.setEffect(new GaussianBlur(2));
            gc.fillOval(starX - starSize/2, starY - starSize/2, starSize, starSize);
        }
    }
    
    private void drawCrystalShape(GraphicsContext gc, double x, double y, double size, double angle) {
        gc.save();
        
        // Color base del cristal con efecto de brillo
        Color crystalColor = Color.web("#B0E0E6", 0.7);
        gc.setFill(crystalColor);
        gc.setStroke(Color.WHITE);
        gc.setLineWidth(1);
        
        // Crear forma de cristal hexagonal
        double[] xPoints = new double[6];
        double[] yPoints = new double[6];
        
        for (int i = 0; i < 6; i++) {
            double pointAngle = Math.toRadians(60 * i + angle);
            xPoints[i] = x + Math.cos(pointAngle) * size/2;
            yPoints[i] = y + Math.sin(pointAngle) * size/2;
        }
        
        // Efecto de brillo
        gc.setEffect(new GaussianBlur(3));
        gc.fillPolygon(xPoints, yPoints, 6);
        
        // Borde del cristal
        gc.setEffect(null);
        gc.strokePolygon(xPoints, yPoints, 6);
        
        gc.restore();
    }
    
    private void drawElementalOrb(GraphicsContext gc, double x, double y, double radius, 
                                double time, String color, double angleOffset) {
        double angle = Math.toRadians(time * 100 + angleOffset);
        double orbX = x + Math.cos(angle) * radius;
        double orbY = y + Math.sin(angle) * radius;
        
        // Tamaño pulsante del orbe
        double orbSize = 20 * (0.8 + Math.sin(time * 3) * 0.2);
        
        // Efecto de brillo
        gc.setEffect(new GaussianBlur(10));
        gc.setFill(Color.web(color, 0.3));
        gc.fillOval(orbX - orbSize, orbY - orbSize, orbSize * 2, orbSize * 2);
        
        // Núcleo del orbe
        gc.setEffect(new GaussianBlur(2));
        gc.setFill(Color.web(color, 0.7));
        gc.fillOval(orbX - orbSize/3, orbY - orbSize/3, orbSize * 2/3, orbSize * 2/3);
        
        gc.setEffect(null);
    }
}