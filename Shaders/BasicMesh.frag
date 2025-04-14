#version 330

in vec2 fragTexCoord;
out vec4 outColor;

uniform sampler2D uTexture;

void main()
{
    // Sample color from texture
    vec4 texColor = texture(uTexture, fragTexCoord);

    // Alpha clip (discard fully or mostly transparent fragments)
    if (texColor.a < 0.1)
        discard;

    outColor = texColor;
}
