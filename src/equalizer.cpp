# include "equalizer.hpp"

# include <vector>
# include <random>
# include <algorithm>
# include <iostream>

// This generates a_k symbols of length K with each a_k belonging to {-1.0, +1.0} chosen uniformly at random
std::vector<double> symbol_generator(int K, unsigned int seed)
{
    // sequence a_k
    std::vector<double> a_k; 
    // pre-allocate memory as we already know the length
    a_k.reserve(K);

    // Pseudo random number generator using Mersenne twister algorithm
    std::mt19937 gen(seed);

    // uniformly selecting -1.0 and +1.0
    std::bernoulli_distribution d(0.5);

    // generating a sequence of length K
    for(int i = 0; i < K; i++)
    {
        // sequence generator
        a_k.push_back( d(gen) ? 1.0 : -1.0 );
    }

    return a_k;
}

// Channel + noise
std::vector<double> channel_sim(const std::vector<double>& a,const std::vector<double>& g, double noise_std, unsigned int seed)
{
    // lenghts of a_k and g_m
    int k = a.size();
    int m = g.size();

    // sequence s_k
    std::vector<double> s(k, 0.0);

    // noise
    std::mt19937 n_gen(seed);
    std::normal_distribution<double> n_d(0.0, (noise_std > 0.0) ? noise_std : 1.0);
    
    // Channel convolution + noise
    for(int j = 0; j < k; j++)
    {
        for(int i = 0; i < m; i++)
        {
            if( j - i >= 0)
            {
                s[j] += g[i]*a[j-i];
            }
            
        }

        s[j] += (noise_std == 0.0 ? 0.0 : n_d(n_gen));
    }
    
    return s;
}

// MSE
double mse( const std::vector<double>& d, const std::vector<double>& d_hat, unsigned int k_valid)
{
    double e = 0.0;
    int n = d.size();

    for(int i = 0; i < n;i++)
    {
        e += (d_hat[i] - d[i])*(d_hat[i] - d[i]);
    }

    return (e/k_valid);
}

// Estimate
std::vector<double> compute_estimate (const std::vector<double>& p, const std::vector<double>& s_k)
{
    int k = s_k.size();
    std::vector<double> d_hat (k, 0.0);
    int L = p.size();

    // Estimate
    for(int i = 0; i < k; i++){
        for(int l = 0; l < L; l++)
        {
            if(i-l-1 > -1 ) {
                d_hat[i] += p[l] * s_k[i-l-1];
            }
            
        }
    }
    
    return d_hat;
}

// Deterministic Gradient Descent
std::vector<double> deterministic_gradient_descent(const std::vector<double>& a, const std::vector<double>& s,unsigned int delta, unsigned int L, double step_size, unsigned int iter)
{
    // parameters P
    std::vector<double> p(L, 0.0);
    unsigned int k_start = std::max(L, delta);

    int K = s.size();
    int k_valid = K-k_start;

    for(int i = 0; i < iter; i++)
    {
        std::vector<double> d_hat = compute_estimate(p,s);
        std::vector<double> grad(L, 0.0);
        double mse_val = 0.0;
        for(int k = k_start; k < K; k++ )
        {
            double e_k = d_hat[k] - a[k-delta];
            mse_val += e_k * e_k;
            
            for(int l = 0; l < L; l++)
            {
                grad[l] += e_k * s[k-l-1];
            }
        }

        for(int l = 0; l < L; l++)
        {
            p[l] -= step_size * (grad[l]/k_valid);
        }

        if(i % 20 == 0)
            std::cout<<"MSE: "<< ( mse_val/k_valid ) <<std::endl;
    }
    return p;
}