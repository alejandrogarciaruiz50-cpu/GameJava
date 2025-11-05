uniform sampler2D texture;
uniform sampler2D noiseTexture;
uniform float threshold;

void main() {
    vec4 color = texture2D(texture, gl_TexCoord[0].xy);
    vec4 noise = texture2D(noiseTexture, gl_TexCoord[0].xy);
    
    float alpha = step(threshold, noise.r);
    gl_FragColor = vec4(color.rgb, color.a * alpha);
}