# pragma once

#include <vector>

// This generates a_k symbols of length K with each a_k belonging to {-1.0, +1.0} chosen uniformly at random
std::vector<double> symbol_generator(int K, unsigned int seed);

// Channel + noise
std::vector<double> channel_sim(const std::vector<double>& a, const std::vector<double>& g, double noise_std, unsigned int seed);

// MSE
double mse(const std::vector<double>& d, const std::vector<double>& d_hat);

// Estimate
std::vector<double> compute_estimate (const std::vector<double>& p, const std::vector<double>& s_k);

// Deterministic Gradient Descent
std::vector<double> deterministic_gradient_descent(const std::vector<double>& a, const std::vector<double>& s,unsigned int delta, unsigned int L, double step_size, unsigned int iter);