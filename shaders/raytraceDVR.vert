#version 440

// from Graphics and Shaders Theory and Practice: 2nd addition, pg 384
//layout(location=0) in vec4 vPos;

//const float SQRT_3 = 1.73205;

//out vec3 fPos;
//out vec3 fDir;

//uniform mat4 mvpMat;
//uniform mat4 mvMat;
//uniform mat4 invMVMat;

//uniform int numSteps=100;

//void main()
//{
//        vec3 stp;

//    //assume perspective projection, but ortho is easy to add
//	//grab pos.
//        fPos=(vPos.xyz+1.)/2.; //normalize vertex space
	
//	//find transformed pos
//        vec4 tempPos=mvMat*vPos;
//        tempPos.w = 0.;
//        vec3 tempSTP = (tempPos.xyz + 1.) / 2.;
//        vec3 eye = vec3(0.5);   //vec3 eye = (vec3(0.)+1.)/2.;
//        stp = tempSTP - eye;

//        fDir = normalize((invMVMat*vec4(stp,0.)).xyz);
//        fDir*=SQRT_3;
//        fDir/=numSteps;

//        gl_Position=mvpMat*vPos;

	
//}


layout(location=0) in vec4 vPos;

uniform mat4 mvpMat;

void main()
{
    gl_Position=mvpMat*vPos;
}
