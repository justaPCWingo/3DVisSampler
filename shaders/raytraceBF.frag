#version 450

in vec3 fPos;



out layout(location=0) vec4 frontPos;
out layout(location=1) vec4 backPos;


void main( )
{
    if(gl_FrontFacing)
    {
        frontPos=vec4(fPos,1.);
        backPos=vec4(0.);
    }
    else
    {
        frontPos=vec4(0.);
        backPos=vec4(fPos,1.);
    }

}

