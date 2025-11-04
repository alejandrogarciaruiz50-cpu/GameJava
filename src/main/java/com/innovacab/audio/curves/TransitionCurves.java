package com.innovacab.audio.curves;

/**
 * Colección de curvas de transición predefinidas para audio
 */
public class TransitionCurves {
    public static final TransitionCurve LINEAR = progress -> progress;
    
    public static final TransitionCurve SMOOTH = progress -> {
        return progress * progress * (3 - 2 * progress);
    };
    
    public static final TransitionCurve QUADRATIC_IN = progress -> {
        return progress * progress;
    };
    
    public static final TransitionCurve QUADRATIC_OUT = progress -> {
        return 1 - (1 - progress) * (1 - progress);
    };
    
    public static final TransitionCurve CUBIC_IN = progress -> {
        return progress * progress * progress;
    };
    
    public static final TransitionCurve CUBIC_OUT = progress -> {
        double p = progress - 1;
        return 1 + p * p * p;
    };
    
    public static final TransitionCurve DRAMATIC = progress -> {
        return Math.pow(progress, 3) * Math.sin(progress * Math.PI * 2);
    };
    
    public static final TransitionCurve EXPONENTIAL = progress -> {
        return progress == 0 ? 0 : Math.pow(2, 10 * (progress - 1));
    };
    
    public static final TransitionCurve BOUNCE = progress -> {
        if (progress < 0.363636) {
            return 7.5625 * progress * progress;
        } else if (progress < 0.727272) {
            double p = progress - 0.545454;
            return 7.5625 * p * p + 0.75;
        } else if (progress < 0.909090) {
            double p = progress - 0.818181;
            return 7.5625 * p * p + 0.9375;
        } else {
            double p = progress - 0.954545;
            return 7.5625 * p * p + 0.984375;
        }
    };
    
    public static TransitionCurve createCustom(double exponent) {
        return progress -> Math.pow(progress, exponent);
    }
    
    public static TransitionCurve createEaseInOut(TransitionCurve easeIn, TransitionCurve easeOut) {
        return progress -> {
            if (progress < 0.5) {
                return easeIn.interpolate(progress * 2) * 0.5;
            } else {
                return easeOut.interpolate((progress - 0.5) * 2) * 0.5 + 0.5;
            }
        };
    }
    
    public static TransitionCurve createComposite(TransitionCurve... curves) {
        return progress -> {
            double result = 0;
            double weight = 1.0 / curves.length;
            for (TransitionCurve curve : curves) {
                result += curve.interpolate(progress) * weight;
            }
            return result;
        };
    }
}