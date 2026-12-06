// Smoke-test shader for bt_smoke (task T1). Rendered via sokol-shdc.
@vs vs
layout(binding=0) uniform vs_params {
    mat4 mvp;
};

in vec2 pos;
in vec3 col;

out vec4 v_color;

void main() {
    gl_Position = mvp * vec4(pos, 0.0, 1.0);
    v_color = vec4(col, 1.0);
}
@end

@fs fs
in vec4 v_color;
out vec4 frag_color;

void main() {
    frag_color = v_color;
}
@end

@program smoke vs fs
