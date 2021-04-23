#version 450

uniform sampler3D volData;
uniform float minVal = 0.0;
uniform float maxVal = 1.0;

uniform bool isOutline = false;
uniform vec4 outlineColor = vec4(0.,0.,0.,1.);
uniform vec3 leftBottomBack=vec3(0);
uniform vec3 rightTopFront=vec3(1);

in vec3 fstu;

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
    //assume data is pre-normalized
        vec3 hsv=vec3(240.-240.*temp,1.,1.);
	return vec4(HsvRgb(hsv),1.);

}

float Lookup(vec3 inVec)
{
	//output temp seems to have its intensity halved; not sure why
        float ret;
        ret=texture(volData,inVec).r;
        return ret;
}

bool inBox(vec3 v)
{
    //https://stackoverflow.com/questions/12751080/glsl-point-inside-box-test/37426532

    vec3 s = step(leftBottomBack, v) - step(rightTopFront, v);
    return s.x*s.y*s.z>0;
}

void main(void)
{
    if(!isOutline)
    {
        if ( !inBox(fstu))
            discard;
        vec3 adj = /*fstu;*/ (fstu - leftBottomBack)/(rightTopFront-leftBottomBack) ;
        float temp=Lookup(adj);
        if (temp<minVal || temp>maxVal)
            discard;
        outColor=ColorForTemp(temp);
    }
    else
        outColor= outlineColor;

}
