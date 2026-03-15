#include <iostream>
#include <cmath>
#include <iomanip>
// function given from python code
double f(double x){
    return std::exp(-0.1*x)*std::sin(2.0*x);
}
//derivative of above function
double df(double x){
    double exp_term = std::exp(-0.1*x);
    double trig_term = (2.0*std::cos(2.0*x)) - (0.1*std::sin(2.0*x));
    return exp_term * trig_term;
}

double newton_raphson(double x0, int niters = 100, double tol = 1e-6){

    double x_old = x0;

    for (int i = 0; i<niters; i++){
        double f_val = f(x_old);
        double df_val = df(x_old);
        //if statement to avoid division by 0
        if (std::abs(df_val) < 1e-15){
            std::cout << "Divergence derivative is 0 at x" << i+1<< std::endl;
            return x_old;
        }

        double x_new = x_old - (f_val/df_val); //to update newton raphson step

        if (std::abs(x_new - x_old) < tol) {
            return x_new;
    }


    x_old = x_new;  //the above if statement up to here checks for convergence and updates xold.

    }
    std::cout << "Warning: did not converge after " << niters << " iterations\n";
    return x_old;
}

int main (){ //there was a linker error so the main reason for this is allow the program to know where to start and end and spit out the output root. 
    double root = newton_raphson(1.0); //this is one step but can be changed for further roots. this will give pi/2
    std::cout << std::setprecision(10) << "Root: " << root << std::endl;
    return 0;
}