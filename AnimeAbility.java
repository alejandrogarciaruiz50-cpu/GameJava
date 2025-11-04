public class AnimeAbility {
    public enum AbilityType {
        // Zen - Maestro de la energía cósmica
        COSMIC_BEAM("cosmic_beam", 200, "Rayo de energía cósmica concentrada", 5),
        STELLAR_SPHERE("stellar_sphere", 500, "Esfera de energía estelar masiva", 10),
        COSMIC_AWAKENING("cosmic_awakening", 0, "Despertar del poder cósmico interior", 0),

        // Kaze - Ninja legendario
        WIND_VORTEX("wind_vortex", 150, "Esfera giratoria de viento cortante", 3),
        NATURE_SYNC("nature_sync", 0, "Sincronización con los elementos naturales", 0),
        SHADOW_WARRIOR("shadow_warrior", 100, "Técnica de guerreros sombra", 2),

        // Storm - El guerrero elástico
        QUANTUM_FORM("quantum_form", 0, "Transformación cuántica del cuerpo", 0),
        THUNDER_STRIKE("thunder_strike", 250, "Impacto devastador de energía", 6),
        ELASTIC_BURST("elastic_burst", 180, "Ráfaga de golpes supersónicos", 4),

        // Atlas - El gigante
        TITAN_SHIFT("titan_shift", 0, "Transformación en gigante de cristal", 0),
        CRYSTAL_ARMOR("crystal_armor", 120, "Armadura de cristales vivientes", 3),
        GIANT_IMPACT("giant_impact", 200, "Golpe sísmico devastador", 5),

        // Kirin - El maestro elemental
        HYDRO_STRIKE("hydro_strike", 150, "Técnica del dragón de agua", 4),
        PHOENIX_DANCE("phoenix_dance", 230, "Danza del fénix místico", 6),
        ELEMENT_FOCUS("element_focus", 0, "Canalización de poder elemental", 0),

        // Military Special Abilities
        ORBITAL_STRIKE("orbital_strike", 400, "Ataque desde satélite orbital", 8),
        EMP_BLAST("emp_blast", 150, "Pulso electromagnético", 4),
        DRONE_SWARM("drone_swarm", 200, "Enjambre de drones de ataque", 5),
        STEALTH_MODE("stealth_mode", 0, "Modo sigilo avanzado", 0),
        TACTICAL_NUKE("tactical_nuke", 500, "Ataque nuclear táctico", 10);

        private final String abilityId;
        private final int damage;
        private final String description;
        private final int cooldown;

        AbilityType(String abilityId, int damage, String description, int cooldown) {
            this.abilityId = abilityId;
            this.damage = damage;
            this.description = description;
            this.cooldown = cooldown;
        }

        public String getAbilityId() { return abilityId; }
        public int getDamage() { return damage; }
        public String getDescription() { return description; }
        public int getCooldown() { return cooldown; }
    }

    private final AbilityType type;
    private int currentCooldown;
    private final String[] animationFrames;

    public AnimeAbility(AbilityType type) {
        this.type = type;
        this.currentCooldown = 0;
        this.animationFrames = loadAnimationFrames(type.getAbilityId());
    }

    private String[] loadAnimationFrames(String abilityId) {
        // Cada habilidad tendrá su propia secuencia de animación
        switch (abilityId) {
            case "cosmic_beam":
                return new String[]{"cosmic_charge", "cosmic_beam", "cosmic_impact", "cosmic_fade"};
            case "wind_vortex":
                return new String[]{"vortex_form", "vortex_spin", "vortex_impact"};
            case "quantum_form":
                return new String[]{"quantum_transform", "quantum_power", "quantum_revert"};
            // ... más animaciones para cada habilidad
            default:
                return new String[]{"default_effect"};
        }
    }

    public boolean canUse() {
        return currentCooldown <= 0;
    }

    public void use() {
        if (canUse()) {
            currentCooldown = type.getCooldown();
            // Iniciar animación
        }
    }

    public void update() {
        if (currentCooldown > 0) {
            currentCooldown--;
        }
    }

    public AbilityType getType() {
        return type;
    }
}