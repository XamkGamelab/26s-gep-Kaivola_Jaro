#version 460

out vec4 FragColor;
in vec2 out_tex_coord;

uniform sampler2D texture_0;
uniform sampler2D texture_1;
uniform vec4 u_color;

void main()
{
    FragColor = texture(texture_0, out_tex_coord) * u_color;
}
