#include <iostream>
#include <vector>
#include <random>
#include <fstream>

void generate_data(std::vector<double>& X, std::vector<double>& Y,
                   double true_w, double true_b, int m){
    //random number setup
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> x_dist(0.0,10.0); //x in [0,10]
    std::normal_distribution<double> noise_dist(0.0,0.5); //noise: mean = 0, std = 0.5

    //generate dataset
    for (int i = 0; i < m; i++){
        double x_val = x_dist(gen) + noise_dist(gen);
        double y_val = true_w * x_val + true_b + noise_dist(gen); // y = 3x + 5 + noise

        X[i] = x_val;
        Y[i] = y_val;
    }

    //write to csv
    std::ofstream file ("data.csv");
    file << "x,y\n";
    for (int i = 0; i < m; i++){
        file << X[i] << "," << Y[i] << "\n";
    }
    file.close();

    std::cout << "data generated: " << m << " points\n";
    std::cout << "true w = " << true_w << " , true b = " << true_b << "\n";
}

void generate_data_multi(std::vector<std::vector<double>>& X, std::vector<double>& Y, double true_w1, double true_w2, double true_b, int m){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> x_dist(0.0,10.0);
    std::normal_distribution<double> noise_dist(0.0,0.5);

    for (int i = 0; i < m; i++){
        double x1 = x_dist(gen) + noise_dist(gen);
        double x2 = x_dist(gen) + noise_dist(gen);
        double y = true_w1*x1 +true_w2*x2 + true_b + noise_dist(gen);

        X[i] = {x1, x2}; //2 features each row
        Y[i] = y;
    }

    //write to csv
    std::ofstream file("data_multi.csv");
    file << "x1,x2,y\n";
    for (int i = 0; i < m; i++){
        file << X[i][0] << "," << X[i][1] << "," << Y[i] << "\n";
    }
    file.close();

    std::cout << "multi variable data generates\n";
    std::cout << "true w1 = " << true_w1 << " , true w2 = " << true_w2 
              << " , true b = " << true_b << "\n";
}

void normal_equation(const std::vector<double>& X, const std::vector<double>& Y, double& w, double& b){
    int m = X.size();

    double sum_x = 0.0; 
    double sum_y = 0.0;
    double sum_xx = 0.0;
    double sum_xy = 0.0;

    for (int i = 0; i < m; i++){
        sum_x += X[i];
        sum_y += Y[i];
        sum_xx += X[i]*X[i];
        sum_xy += X[i]*Y[i];
    }

    double denom = m * sum_xx - sum_x * sum_x;

    w = (m * sum_xy - sum_x * sum_y) / denom; //numerator for w*
    b = (sum_y * sum_xx - sum_x * sum_xy) / denom; //numerator for b*
}

void gradient_descent(const std::vector<double>& X, const std::vector<double>&Y, double& w, double& b, double learning_rate, int iterations){
    int m = X.size();
    w = 0.0;
    b = 0.0;

    for (int iter = 0; iter<iterations; iter++){
        double dw = 0.0; 
        double db = 0.0;

        //compute the gradient by summing over all of the datapoints

        for (int i = 0; i < m; i++){
            double y_hat = w * X[i] + b;
            double error = y_hat - Y[i];

            dw += error * X[i];
            db += error;
        }

        //average the grad over m points

        dw /= m;
        db /= m;

        //update rule: move opposite to gradient
        w = w - learning_rate * dw;
        b = b - learning_rate *db;

        //print loss every 100 iterations to see convergence

        if (iter % 100 == 0){
            double loss = 0.0;
            for (int i = 0; i < m; i++){
                double e = w*X[i]+b-Y[i];
                loss += e*e;
            }
            loss /= (2.0*m);
            std::cout << "iter " << iter << " | loss = " << loss << " | w = " << w << " | b " << b << "\n";
        }
    }
}

void gradient_descent_multi(const std::vector<std::vector<double>>& X, const std::vector<double>& Y, std::vector<double>& w, double& b, double learning_rate, int iterations){
    int m = X.size();
    int n = X[0].size();

    //initialise all weights to 0
    w.assign(n,0.0);
    b = 0.0;

    for(int iter = 0; iter < iterations; iter++){
        std::vector<double> dw(n,0.0);
        double db = 0.0;
        //comput gradients over m
        for (int i = 0; i < m; i++){
            //computer yhate
            double y_hat = b; 
            for (int j = 0; j < n; j++){
                y_hat += w[j] * X[i][j];
            }

            double error = y_hat - Y[i];

            //accumulate gradient for each weight
            for (int j = 0; j < n; j++){
                dw[j] += error * X[i][j];

            }

            db += error;

        }
        //average and update eahc weight
        for (int j = 0; j < n; j++){
            dw[j] /= m;
            w[j] = w[j] - learning_rate *dw[j];
        }

        db /= m;
        b = b - learning_rate * db;

        //print loss every 5000 iterations

        if (iter % 5000 == 0){
            double loss = 0.0; 
            for (int i = 0; i < m; i++){
                double y_hat =  b;
                for (int j = 0; j < n; j++) y_hat += w[j] * X[i][j];
                    double e = y_hat - Y[i];
                    loss += e*e;
            }
            loss /= (2.0 * m);
            std::cout << "iter " << iter << " | loss = " << loss << " | w1 = " << w[0] << " | w2 = " << w[1] << " | b = " << b << "\n";
        }



    }
}



int main(){

    int m = 100;

    //single variable
    std::vector<double> X(m), Y(m);
    generate_data(X,Y,3.0,5.0,m);

    //normal equation
    double w_normal, b_normal;
    normal_equation(X,Y,w_normal,b_normal);
    std::cout<< "\nnormal equation ";
    std::cout<< "w* = " << w_normal << " , b* = " << b_normal << "\n";

    //multi-variable
    std::vector<std::vector<double>> X_multi(m, std::vector<double>(2));
    std::vector<double> Y_multi(m);
    generate_data_multi(X_multi, Y_multi, 3.0, 2.0, 5.0, m);

    //gradient descnet
    double w_gd, b_gd;
    gradient_descent(X,Y,w_gd,b_gd,0.01,1000);
    std::cout << "\n Gradient Descent:\n";
    std::cout << "w* = " << w_gd << " b* = " << b_gd << "\n";

    //comparison
    std::cout << "\nComparison:\n";
    std::cout << "True:            w = 3.0  , b = 5.0\n"; //spacing is for terminal format
    std::cout << "Normal Equation: w = " << w_normal << " , b =" << b_normal << "\n";
    std::cout << "Gradient Descent: w = " << w_gd << " , b = " << b_gd << "\n";

    //gradien descent multi
    std::vector<double> w_multi;
    double b_multi;
    gradient_descent_multi(X_multi, Y_multi, w_multi, b_multi, 0.001, 200000); //had to increae it to 20000 from because b converges slower than w and values were way off.

    std::cout << "\nMulti Variable Gradient Descent\n";
    std::cout << "w1* = " << w_multi[0] << " , w2* = " << w_multi[1] 
          << " , b* = " << b_multi << "\n";

    std::cout << "\nMulti Comparison\n";
    std::cout << "True:             w1 = 3.0 , w2 = 2.0 , b = 5.0\n";
    std::cout << "Gradient Descent: w1 = " << w_multi[0] << " , w2 = " << w_multi[1] 
          << " , b = " << b_multi << "\n";

    return 0;

}
