#version 450

uniform float tolerance= 1e-3;

uniform float selectVal = 0.;
uniform bool useShading = false;

uniform sampler3D volData;
uniform sampler2D frontTex;
uniform sampler2D backTex;


uniform float stepSize=0.001;
uniform vec2 screenSize;

uniform mat3 normMat;

out vec4 outColor;

vec3
HsvRgb( const vec3 hsv)
{
        vec3 rgb=vec3(0.0);
        bool done = false;
        // guarantee valid input:

        float h = hsv[0] / 60.;
        while( h >= 6. )	h -= 6.;
        while( h <  0. ) 	h += 6.;

        float s = hsv[1];
        if( s < 0. )
                s = 0.;
        if( s > 1. )
                s = 1.;

        float v = hsv[2];
        if( v < 0. )
                v = 0.;
        if( v > 1. )
                v = 1.;


        // if sat==0, then is a gray:

        if( s == 0.0 )
        {
                done=true;
                rgb=vec3(v);
        }

        // get an rgb from the hue itself:

        if(!done)
        {
                float i = floor( h );
                float f = h - i;
                float p = v * ( 1. - s );
                float q = v * ( 1. - s*f );
                float t = v * ( 1. - ( s * (1.-f) ) );

                switch( int(i) )
                {
                        case 0:
                                rgb=vec3(v,t,p);
                                break;

                        case 1:
                                rgb=vec3(q,v,p);
                                break;

                        case 2:
                                rgb=vec3(p,v,t);
                                break;

                        case 3:
                                rgb=vec3(p,q,v);
                                break;

                        case 4:
                                rgb=vec3(t,p,v);

                                break;

                        case 5:
                                rgb=vec3(v,p,q);
                                break;
                }
        }
        return rgb;
}

vec4 ColorForTemp(float temp)
{
    //assume temp has been normalized
        precise vec3 hsv=vec3(240.-240.*temp,1.,1.);
        return vec4(HsvRgb(hsv),1.);

}

float Lookup(vec3 inVec)
{
        //output temp seems to have its intensity halved; not sure why
        return texture(volData,inVec).r;
}

//vec3 isonorm(vec3 pos,float intense)
//{
//   // https://martinopilia.com/posts/2018/09/17/volume-raycasting.html
//    vec3 dxyz=vec3(
//                Lookup(pos+vec3(stepSize,0.,0.)),
//                Lookup(pos+vec3(0.,stepSize,0.)),
//                Lookup(pos+vec3(0.,0.,stepSize))
//                )-intense;

//    return -normalize(normMat*dxyz);
//}


//void main()
//{
//    vec2 pxLoc = gl_FragCoord.xy / screenSize;
//    vec3 pos = texture(frontTex,pxLoc).xyz;
//    vec3 finish = texture(backTex,pxLoc).xyz;
//    vec3 step = normalize(finish-pos)*stepSize;

//    float astar=1.;
//    vec3 cstar = vec3(0.);

//    outColor=vec4(0.);
//    for (; all(greaterThanEqual(pos,vec3(0.))) && all(lessThanEqual(pos,vec3(1.))); pos+=step)
//    {
//        float temp=Lookup(pos);
//        if(abs(selectVal-temp)< tolerance)
//        {
//            outColor=vec4(ColorForTemp(temp).xyz,1.);
//            if (useShading)
//            {
//                //for normal -- https://martinopilia.com/posts/2018/09/17/volume-raycasting.html

//                const vec3 staticLightPos = vec3(1.,0.,1.);

//                pos-=step*0.5;
//                temp=Lookup(pos);
//                pos-=step*(abs(selectVal-temp)<tolerance ? 0.25:-0.25);
//                temp=Lookup(pos);

//                vec3 L = normalize(staticLightPos-pos);
//                vec3 V = -normalize(step);
//                vec3 N = isonorm(pos,temp);
//                vec3 H = normalize(L+V);
//                float diffuse = max(.5,dot(N,L));
//                outColor.xyz*=diffuse;
//            }
//            break;
//        }
//    }

//}

vec3 isonorm(vec3 pos,float intense)
{
   // https://martinopilia.com/posts/2018/09/17/volume-raycasting.html
    vec3 dxyz1=vec3(
                Lookup(pos+vec3(stepSize,0.,0.)),
                Lookup(pos+vec3(0.,stepSize,0.)),
                Lookup(pos+vec3(0.,0.,stepSize))
                )-intense;
    vec3 dxyz2=vec3(
                Lookup(pos-vec3(stepSize,0.,0.)),
                Lookup(pos-vec3(0.,stepSize,0.)),
                Lookup(pos-vec3(0.,0.,stepSize))
                )-intense;

    return -normalize(normMat*((dxyz1-dxyz2)/2.));
}

vec3 bisection(vec3 left, vec3 right)
{
    // https://martinopilia.com/posts/2018/09/17/volume-raycasting.html

    for(int i=0;i<4;++i)
    {
        vec3 mid = (right+left)*0.5;
        float cM = Lookup(mid);
        if (cM < selectVal)
            left = mid;
        else
            right = mid;
    }
    return (right+left)*0.5;
}

void main()
{
    // https://martinopilia.com/posts/2018/09/17/volume-raycasting.html

    vec2 pxLoc = gl_FragCoord.xy / screenSize;
    vec3 pos = texture(frontTex,pxLoc).xyz;
    vec3 finish = texture(backTex,pxLoc).xyz;
    vec3 step = normalize(finish-pos)*stepSize;

    float astar=1.;
    vec3 cstar = vec3(0.);

    outColor=vec4(0.);
    for (; all(greaterThanEqual(pos,vec3(0.))) && all(lessThanEqual(pos,vec3(1.))); pos+=step)
    {
        float temp=Lookup(pos);
        float temp2=Lookup(pos+step);

        if(((temp-selectVal)<0. && (temp2-selectVal)>=0.0) || ((temp2-selectVal)<0. && (temp-selectVal)>=0.0))
        {
            outColor=vec4(ColorForTemp(temp).xyz,1.);

            if (useShading)
            {
                //for normal -- https://martinopilia.com/posts/2018/09/17/volume-raycasting.html

                const vec3 staticLightPos = vec3(1.,0.,1.);

                temp=Lookup(bisection(pos,pos+step));

                vec3 L = normalize(staticLightPos-pos);
                vec3 V = -normalize(step);
                vec3 N = isonorm(pos,temp);
                vec3 H = normalize(L+V);
                float diffuse = max(.5,dot(N,L));
                outColor.xyz*=diffuse;
            }
            break;
        }
    }

}
