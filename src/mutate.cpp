#include "mutate.hpp"


static double Randomiser::randomDouble()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    double lower_bound = 10.0;
    double upper_bound = 20.0;
    std::uniform_real_distribution<double> dis(lower_bound, upper_bound);
    return dis(gen);
}
static int Randomiser::randomInt()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    int lower_bound = 10;
    int upper_bound = 20;
    std::uniform_int_distribution<int> dis(lower_bound, upper_bound);
    return dis(gen);
}