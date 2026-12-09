#version 460 core

out vec4 Output;

in vec2 o_TextureCoordinates;

uniform sampler2D u_Input;
uniform vec2 u_Resolution;

void main()
{
	vec2 texelSize = 1.0 / u_Resolution;
	float x = texelSize.x;
	float y = texelSize.y;

	vec3 a = texture(u_Input, vec2(o_TextureCoordinates.x - 2 * x,  o_TextureCoordinates.y + 2 * y)).rgb;
    vec3 b = texture(u_Input, vec2(o_TextureCoordinates.x,          o_TextureCoordinates.y + 2 * y)).rgb;
    vec3 c = texture(u_Input, vec2(o_TextureCoordinates.x + 2 * x,  o_TextureCoordinates.y + 2 * y)).rgb;

    vec3 d = texture(u_Input, vec2(o_TextureCoordinates.x - 2 * x,  o_TextureCoordinates.y)).rgb;
    vec3 e = texture(u_Input, vec2(o_TextureCoordinates.x,          o_TextureCoordinates.y)).rgb;
    vec3 f = texture(u_Input, vec2(o_TextureCoordinates.x + 2 * x,  o_TextureCoordinates.y)).rgb;

    vec3 g = texture(u_Input, vec2(o_TextureCoordinates.x - 2 * x,  o_TextureCoordinates.y - 2 * y)).rgb;
    vec3 h = texture(u_Input, vec2(o_TextureCoordinates.x,          o_TextureCoordinates.y - 2 * y)).rgb;
    vec3 i = texture(u_Input, vec2(o_TextureCoordinates.x + 2 * x,  o_TextureCoordinates.y - 2 * y)).rgb;

    vec3 j = texture(u_Input, vec2(o_TextureCoordinates.x - x,      o_TextureCoordinates.y + y)).rgb;
    vec3 k = texture(u_Input, vec2(o_TextureCoordinates.x + x,      o_TextureCoordinates.y + y)).rgb;
    vec3 l = texture(u_Input, vec2(o_TextureCoordinates.x - x,      o_TextureCoordinates.y - y)).rgb;
    vec3 m = texture(u_Input, vec2(o_TextureCoordinates.x + x,      o_TextureCoordinates.y - y)).rgb;

    Output.a = 1.0;
    Output.rgb = e * 0.125;
    Output.rgb += (a + c + g + i) * 0.03125;
    Output.rgb += (b + d + f + h) * 0.0625;
    Output.rgb += (j + k + l + m) * 0.125;
    Output.rgb = max(Output.rgb, vec3(0.0001f));
}