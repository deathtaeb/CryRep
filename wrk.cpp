#include<iostream>
#include<cmath>
#include<float.h>
#include<fstream>
#include<string>
#include"json.hpp"
using json = nlohmann::json;

bool nearlyEqual (float a, float b, float eps)
{
    float absA = fabs(a);
    float absB = fabs(b);
    float diff = fabs(a-b);

    if (a == b)
    {
        return true;
    }
    else if (a == 0 || b == 0 || diff < FLT_MIN)
    {
        return (diff < (eps * FLT_MIN));
    }
    else
    {
        return (diff / (absA + absB) < eps);
    }
}

void euler( double& x, double& v, double delta_t, double w_2 )
{
    double x_new = x + delta_t * v;
    double v_new = v - delta_t * w_2 * x;
    x = x_new;
    v = v_new;
}

void heun (double& x, double& v, double delta_t, double w_2)
{
    double x_tmp = x + delta_t * v,
           v_tmp = v - delta_t * w_2 * x;
    double x_new = x + (delta_t/2) * ((delta_t * v) + (delta_t * v_tmp)),
           v_new = v + (delta_t/2) * ((-w_2*x) + (-w_2*x_tmp));
    x = x_new;
    v = v_new;
}

int main(int argc, char* argv[])
{
    std::string path = "C:\\Prj\\Lis\\cfg.json";
    if(argc > 1) path = argv[1];
    std::ifstream f(path);
    json j = json::parse(f);
    
    
    double R = j["R"], delta_t = j["delta_t"], w = j["w"];
    double w_2 = pow(w, 2); 
    double x = R, v = 0, t = 0;
    long int step_number = j["step_number"];
    int k = 0;
    std::string alg = j["alg"];

    std::vector<double> buff_x(1000, 0.0);
    std::string write_path = j["write_path"];
    std::ofstream out;
    out.open(write_path, std::ios::binary);

    for(int i = 0; i < step_number; i++)
    {
        if (alg == "euler") euler(x, v, delta_t, w_2);
        if (alg == "heun") euler(x, v, delta_t, w_2);
        buff_x[i%1000] = x;
        t = t + delta_t;
        if(i % 1000 == 999) out.write(reinterpret_cast<const char*>(&buff_x[0]), sizeof(double)*buff_x.size());
    }
    
    return 0;
}