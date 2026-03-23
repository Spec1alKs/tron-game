#version 330 core

uniform sampler2D texture;
uniform vec2 resolution;

out vec4 fragColor;

void main()
{
    vec2 uv = gl_FragCoord.xy / resolution;
    uv.y = 1.0 - uv.y;

    vec4 base = texture2D(texture, uv);

    vec4 glow = vec4(0.0);
    float spread = 3.0 / resolution.x;

    // inner glow ring
    glow += texture2D(texture, uv + vec2( spread,  0.0));
    glow += texture2D(texture, uv + vec2(-spread,  0.0));
    glow += texture2D(texture, uv + vec2( 0.0,  spread));
    glow += texture2D(texture, uv + vec2( 0.0, -spread));
    glow += texture2D(texture, uv + vec2( spread,  spread));
    glow += texture2D(texture, uv + vec2(-spread,  spread));
    glow += texture2D(texture, uv + vec2( spread, -spread));
    glow += texture2D(texture, uv + vec2(-spread, -spread));

    // outer glow ring
    float spread2 = 6.0 / resolution.x;
    glow += texture2D(texture, uv + vec2( spread2,  0.0))    * 0.6;
    glow += texture2D(texture, uv + vec2(-spread2,  0.0))    * 0.6;
    glow += texture2D(texture, uv + vec2( 0.0,  spread2))    * 0.6;
    glow += texture2D(texture, uv + vec2( 0.0, -spread2))    * 0.6;
    glow += texture2D(texture, uv + vec2( spread2,  spread2)) * 0.4;
    glow += texture2D(texture, uv + vec2(-spread2,  spread2)) * 0.4;
    glow += texture2D(texture, uv + vec2( spread2, -spread2)) * 0.4;
    glow += texture2D(texture, uv + vec2(-spread2, -spread2)) * 0.4;

    // outermost glow ring
    float spread3 = 10.0 / resolution.x;
    glow += texture2D(texture, uv + vec2( spread3,  0.0))    * 0.3;
    glow += texture2D(texture, uv + vec2(-spread3,  0.0))    * 0.3;
    glow += texture2D(texture, uv + vec2( 0.0,  spread3))    * 0.3;
    glow += texture2D(texture, uv + vec2( 0.0, -spread3))    * 0.3;

    glow /= 12.0;
    glow *= 2.5;  // glow intensity, increase for more bloom

    fragColor = clamp(base + glow, 0.0, 1.0);
}