#include <stdio.h>
#include <math.h>  


typedef struct {
	double R;  
	double r;   
	double h;  
} Ring;


double vol(Ring rg) {
	return M_PI * (rg.R*rg.R - rg.r*rg.r) * rg.h;
}


double area(Ring rg) {
	return 2*M_PI*rg.R*rg.h + 2*M_PI*rg.r*rg.h + 2*M_PI*(rg.R*rg.R - rg.r*rg.r);
}

int main() {
	Ring rg; 
	
	printf("外圆半径 R：");
	scanf("%lf", &rg.R);
	printf("内圆半径 r：");
	scanf("%lf", &rg.r);
	printf("高度 h：");
	scanf("%lf", &rg.h);
	
	
	if (rg.r >= rg.R) {
		printf("错误\n");
		return 1;
	}
	

	double v = vol(rg);
	double s = area(rg);
	
	printf("体积：%.2lf\n", v);
	printf("表面积：%.2lf\n", s);
	
	return 0;
}
