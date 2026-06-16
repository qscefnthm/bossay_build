#include <stdio.h>
#include <string.h>

#include "sanjiaohanshu.h"

//#include "libm.h"
//#include "math.h"
//#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"

#include <math.h>
#include <stdint.h>


#define PI 3.1415926535898

double MYsin(double x)
{
   double result=x,temp=x;
   double den=x,fac=1;
   int n=1,sign=1;
   int errcnt;     //新增语句

   int inta = (int)(x/(2*PI));
   x = x-inta*2*PI;

   result=temp=den=x;

   while((temp>1e-10)||(temp<-1e-10))        
   {
       n++;fac*=n;den*=x;
       n++;fac*=n;den*=x;
       temp=den/fac;sign=-sign;
       result=sign>0?result+temp:result-temp;
   }

   if(fabs(result)<1e-20)
   	errcnt++;

   return result;
}


double MYcos(double x)
{
   double result=1.0,temp=1.0;
   double den=1,fac=1;
   int n=0,sign=1;
   int errcnt;     //新增语句

   int inta = (int)(x/(2*PI));
   x = x-inta*2*PI;

   while((temp>1e-10)||(temp<-1e-10))        
   {
       n++;fac*=n;den*=x;
       n++;fac*=n;den*=x;
       temp=den/fac;sign=-sign;
       result=sign>0?result+temp:result-temp;
   }

   if(fabs(result)<1e-20)
   	errcnt++;

   return result;
}


