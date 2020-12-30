#version 450

//in vec3 fPos;
//in vec3 fDir;


//uniform float minVal = 0.;
//uniform float maxVal = 1.;
//uniform float sOpacity = 1.;

//uniform sampler3D volData;

//uniform int numSteps=100;
//uniform bool useOmitOpacity=false;

//out vec4 outColor;

uniform float minVal = 0.;
uniform float maxVal = 1.;
uniform float sOpacity = 1.;

uniform sampler3D volData;
uniform sampler2D frontTex;
uniform sampler2D backTex;

uniform float stepSize=0.001;
uniform bool useOmitOpacity=false;
uniform vec2 screenSize;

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
        vec3 hsv=vec3(240.-240.*temp,1.,1.);
        return vec4(HsvRgb(hsv),1.);

}

float Lookup(vec3 inVec)
{
        //output temp seems to have its intensity halved; not sure why
        return texture(volData,inVec).r;
}


void main()
{
    vec2 pxLoc = gl_FragCoord.xy / screenSize;
    vec3 pos = texture(frontTex,pxLoc).xyz;
    vec3 finish = texture(backTex,pxLoc).xyz;
    vec3 step = normalize(finish-pos)*stepSize;

    float astar=1.;
    vec3 cstar = vec3(0.);

    for (; all(greaterThanEqual(pos,vec3(0.))) && all(lessThanEqual(pos,vec3(1.))); pos+=step)
    {
        float temp=Lookup(pos);
        float alpha = sOpacity;
        if (!useOmitOpacity)
        {
            if (temp<minVal || temp>maxVal)
                alpha=0.;
        }
        else
        {
            if (temp>=minVal && temp<=maxVal)
                alpha=1.;
        }
        vec3 rgb = ColorForTemp(temp).xyz;

        cstar+=astar*alpha*rgb;
        astar*=(1.-alpha);

        if (astar==0.)
            break;
    }
    outColor = vec4(cstar,1.-astar);

}

//void main( )
//{
//    float astar=1.;
//    vec3 cstar = vec3(0.);
//    vec3 pos = fPos;

//    int i=0;
//    for (; i< numSteps; pos+=fDir,++i)
//    {
//        if ( any(lessThan(pos,vec3(0.))) || any(greaterThan(pos,vec3(1.))))
//            continue;

//        float temp=Lookup(pos);
//        float alpha = sOpacity;
//        if (!useOmitOpacity)
//        {
//            if (temp<minVal || temp>maxVal)
//                alpha=0.;
//        }
//        else
//        {
//            if (temp>=minVal && temp<=maxVal)
//                alpha=1.;
//        }
//        vec3 rgb = ColorForTemp(temp).xyz;

//        cstar+=astar*alpha*rgb;
//        astar*=(1.-alpha);

//        if (astar==0.)
//            break;
//    }

//    outColor = vec4(cstar,1.-astar);

//}

