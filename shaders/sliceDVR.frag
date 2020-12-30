#version 450

in vec3 fPos;


uniform float minVal = 0.;
uniform float maxVal = 1.;
uniform float sOpacity = 1.;
uniform sampler3D volData;

uniform bool useOmitOpacity=false;

uniform vec3 texThresh=vec3(1.,1.,1.);
uniform sampler3D volDatas[8];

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
        return texture(volDatas[0],inVec).r;
}

float LookupSub(vec3 inVec)
{
   int texInd = 0;
   vec3 lBound=vec3(0);
   vec3 uBound = texThresh;

   int indShift=1;
   for (int i = 0; i<3; ++i,indShift*=2)
   {
       if (inVec[i] > texThresh[i])
       {
           texInd+=indShift;
           lBound[i] = uBound[i];
           uBound[i] = 1.;
       }
   }

    vec3 adjStu=(inVec-lBound)/(uBound-lBound);

    return texture(volDatas[texInd],adjStu).r;
}

void main( )
{
    float temp=0.;
    float opac=sOpacity;

    if ( any(lessThan(fPos,vec3(0.))) || any(greaterThan(fPos,vec3(1.))))
        discard;
    else
    {
        //temp = LookupSub(fPos);
        temp = Lookup(fPos);
        if (useOmitOpacity)
        {
           if (temp>=minVal && temp<=maxVal)
             opac = 1.;
        }
        else if (temp<minVal || temp>maxVal)
               discard;

    }
    outColor = ColorForTemp(temp);
    outColor.a=opac;
}

