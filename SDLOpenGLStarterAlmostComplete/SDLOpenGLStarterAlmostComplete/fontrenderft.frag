#version 410

in vec2 TexCoords;
out vec4 color;
uniform sampler2D text;
uniform vec3 textColour;

void main () {
	float alpha = texture(text ,TexCoords ).r;

	vec4 sampled = vec4 ( 1.0, 1.0, 1.0 , alpha );

	color = vec4(textColour, 1.0) * sampled;
}