#version 460 core

out vec4 Output;

in vec2 o_TextureCoordinates;

uniform sampler2D u_Input;

void main()
{
    vec2 texelSize = 1.0 / vec2(textureSize(u_Input, 0));

	float x = texelSize.x;
	float y = texelSize.y;

	vec3 a = texture(u_Input, vec2(o_TextureCoordinates.x - x,  o_TextureCoordinates.y + y)).rgb;
    vec3 b = texture(u_Input, vec2(o_TextureCoordinates.x,      o_TextureCoordinates.y + y)).rgb;
    vec3 c = texture(u_Input, vec2(o_TextureCoordinates.x + x,  o_TextureCoordinates.y + y)).rgb;

    vec3 d = texture(u_Input, vec2(o_TextureCoordinates.x - x,  o_TextureCoordinates.y)).rgb;
    vec3 e = texture(u_Input, vec2(o_TextureCoordinates.x,      o_TextureCoordinates.y)).rgb;
    vec3 f = texture(u_Input, vec2(o_TextureCoordinates.x + x,  o_TextureCoordinates.y)).rgb;

    vec3 g = texture(u_Input, vec2(o_TextureCoordinates.x - x,  o_TextureCoordinates.y - y)).rgb;
    vec3 h = texture(u_Input, vec2(o_TextureCoordinates.x,      o_TextureCoordinates.y - y)).rgb;
    vec3 i = texture(u_Input, vec2(o_TextureCoordinates.x + x,  o_TextureCoordinates.y - y)).rgb;

    Output.a = 1.0;
    Output.rgb = e * 4.0;
    Output.rgb += (b + d + f + h) * 2.0;
    Output.rgb += (a + c + g + i);
    Output.rgb *= 1.0 / 16.0;
}