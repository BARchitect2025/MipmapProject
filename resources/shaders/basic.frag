#version 330 core

in vec2 v_TexCoord;
out vec4 FragColor;

uniform sampler2D u_Texture;

void main() {
    vec4 tColor = texture(u_Texture, v_TexCoord);

    if (tColor.a < 0.025) {
        discard;
    }

    FragColor = tColor;
}