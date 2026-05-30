#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/chaos.h"

Formula chaos_formulas[] = {
    {1,"Logistic Map","x_{n+1}=rx_n(1-x_n)","Population growth with chaos",
     {"r","Initial x"}, ""},
    {2,"Feigenbaum Constant","δ=4.669201","Bifurcation ratio",""},
    {3,"Lorenz System","dx/dt=σ(y-x); dy/dt=x(ρ-z)-y; dz/dt=xy-βz","Atmospheric convection model",
     {"σ","ρ","β"}, ""},
    {4,"Lyapunov Exponent","λ=lim(1/n)Σln|f'(x_i)|","Chaos measure",""},
    {5,"Mandelbrot Set","z=z²+c","Fractal set",
     {"Re(c)","Im(c)"}, ""},
    {6,"Hopf Bifurcation","","Fixed point to limit cycle",""},
    {7,"Period Doubling","","Route to chaos",""},
    {8,"Strange Attractor","","Fractal attractor in phase space",""},
    {9,"Sierpinski Triangle","","Self-similar fractal",""},
    {10,"Koch Snowflake","","Infinite perimeter fractal",""},
};
int chaos_formula_count = sizeof(chaos_formulas) / sizeof(chaos_formulas[0]);

void chaos_init(void){printf("  [CHA] %d formulas loaded.\n",chaos_formula_count);}
int chaos_menu(void){for(int i=0;i<chaos_formula_count;i++)printf("  %2d. %s: %s\n",i+1,chaos_formulas[i].name,chaos_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}
void chaos_run_calculation(int choice){
    if(choice<1||choice>chaos_formula_count)return;Formula *f=&chaos_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}
    double r=0;
    if(choice==1){double x=v[1];for(int i=0;i<100;i++)x=v[0]*x*(1-x);for(int i=0;i<10;i++){x=v[0]*x*(1-x);r=x;}printf("  After 100 iters: ");}
    else if(choice==5){double zx=0,zy=0;int iter=0;for(;iter<100;iter++){double tmp=zx*zx-zy*zy+v[0];zy=2*zx*zy+v[1];zx=tmp;if(zx*zx+zy*zy>4)break;}r=iter;}
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}
void chaos_show_info(int choice){
    if(choice<1||choice>chaos_formula_count)return;Formula *f=&chaos_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);printf("\n  Unit: %s\n",f->result_unit);
}
