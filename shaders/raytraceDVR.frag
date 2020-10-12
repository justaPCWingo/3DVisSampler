#version 450

in vec3 fPos;
in vec3 fDir;


uniform float minVal = 0.;
uniform float maxVal = 1.;
uniform float sOpacity = 1.;
uniform sampler3D volData;

uniform int numSteps=100;
uniform bool useOmitOpacity=false;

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


void main( )
{
    float astar=1.;
    vec3 cstar = vec3(0.);
    vec3 pos = fPos;

    int i=0;
    for (; i< numSteps; pos+=fDir,++i)
    {
        if ( any(lessThan(pos,vec3(0.))) || any(greaterThan(pos,vec3(1.))))
            continue;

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


//    float temp=Lookup((fPos+hExts)/(2.*hExts));
//        outColor=vec4(ColorForTemp(temp).xyz,1.);
//        float temp;
//        vec3 curr=fPos;	//first coord will always be on surface
//        vec3 texRef;
//        outColor=vec4(0.); //start with black, full transparency
//        vec3 stepDir=normalize(fDir); //direction to step
//        float sTrans=1.-sOpacity;	//amount to decrease transparency by with each valid color spot
//        float depthInfluence=1.;	//measure of how much transparency remains

//        //find texture space coord.
//        texRef=(curr+vec3(1.))/2.;

//        outColor = vec4(1.0,0.0,0.0,1.0);
//        //only check if all coords are [0,1]
//        if(all(lessThanEqual(texRef,vec3(1.))) && all(greaterThanEqual(texRef,vec3(0.))))
//        {
//            outColor = vec4(0.0,1.0,0.0,1.0);

//                //look up temperature
//                temp=Lookup(texRef);

//                //only add value if temp is within range bounds
//                if(temp>=sRange[0] && temp<=sRange[1])
//                {
//                    outColor = vec4(0.0,0.0,1.0,1.0);

//                }
//        }



//        //apply depth
//        if(useFog) //linear fog
//        {
//                float fog = smoothstep(fogStart,fogEnd,fFogz) * (1.0-fogDensity);
//                outColor=mix(outColor,fogColor,fog);
//        }

}

