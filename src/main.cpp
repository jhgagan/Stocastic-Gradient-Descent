# include <iostream>
# include <vector>
# include "equalizer.hpp"

int main(){
    unsigned int seed = 100;
    
    // run parameters
    unsigned int K = 10000;                                     // number of symbols
    double noise_std = 0.0;                                     // noise standard deviation
    std::vector<double> a_k = symbol_generator(K, seed);        // symbol sequence
    std::vector<double> g_m = {1.0, 0.5};                       // channel
    unsigned int delta = 1;                                     // decision delay
    unsigned int L = 5;                                         // Number of FIR taps
    double step_size = 0.1;                                     // Step size of gradient descent
    unsigned int num_iter = 200;                                    // Number of iterations

    std::vector<double> s_k = channel_sim( a_k, g_m, noise_std, seed);

    // std::cout<<"a_k: [";
    // for(auto s: a_k)
    // {
    //     std::cout<<" "<<s;
    // }

    // std::cout<<"]"<<std::endl<<"s_k: ["; 
    // for(auto s: s_k)
    // {
    //     std::cout<<" "<<s;
    // }
    // std::cout<<" ]"<<std::endl;

    std::vector<double> p = deterministic_gradient_descent(a_k, s_k, delta, L, step_size, num_iter);

    std::cout<<"Estimated system parameters: [";
    for(auto p_k: p)
    {
        std::cout<<" "<<p_k; 
    }
    std::cout<<"]"<<std::endl;

    return 0;
}