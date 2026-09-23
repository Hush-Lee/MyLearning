float circle(vec2 st,vec2 center,float radius){
   float dist = length(st - center);
    
    // 2. 用 smoothstep 做出平滑过渡的边缘（0.005 是边缘抗锯齿的模糊宽度）
    // 当 dist < radius - 0.005 时，返回 1.0 (圆内部)
    // 当 dist > radius 时，返回 0.0 (圆外部)
    return smoothstep(radius, radius - 0.005, dist); 
}
void main(){
    vec2 st = gl_FragCoord.xy/iResolution.xy;
    vec3 color = vec3(0.0);

    st.x *= iResolution.x/iResolution.y;
    vec2 center = vec2(sin(iTime)+1.0,-(pow(sin(iTime),2.0))+1.0);
    float pct = circle(st,center,0.3);
    color = (1.0-pct)*color+pct*vec3(1.0,0.5,0.1);
    gl_FragColor = vec4(color,1.0);
}