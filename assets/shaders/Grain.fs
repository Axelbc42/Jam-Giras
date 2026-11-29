#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform float time;
uniform float intensity;
out vec4 finalColor;

// --- Grano ---
const float GRAIN = 1.5;
const float GRAIN_FPS = 6.0;   // cuantas veces cambia por segundo

// --- Vineta ---
const float VIG_STRENGTH = 0.8; 
const vec3  VIG_TINT = vec3(0.70, 0.64, 0.60);    // tono calido, tipo papel envejecido

float hash12(vec2 p) {
    vec3 p3 = fract(vec3(p.xyx) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}

void main() {
    vec4 c = texture(texture0, fragTexCoord) * colDiffuse * fragColor;

    float t = floor(time * GRAIN_FPS);
    vec2 offset = vec2(hash12(vec2(t, 1.7)), hash12(vec2(t, 9.2))) * 500.0;
    float n = hash12(floor(gl_FragCoord.xy / GRAIN) + offset) - 0.5;
    c.rgb += n * intensity;

    float d = length(fragTexCoord - 0.5);              
    float vig = smoothstep(0.30, 0.90, d);
    c.rgb *= mix(vec3(1.0), VIG_TINT, vig * VIG_STRENGTH);

    finalColor = c;
}