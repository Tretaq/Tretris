#pragma once
#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

class Bag {
public:
    Bag() : rng_(std::random_device{}()){}
    int next() {
        if (bag_.empty()) reffil();
        int value = bag_.back();
        bag_.pop_back();
        return value;
    }
private:
    void reffil() {
        bag_.resize(7);
        std::iota(bag_.begin(),bag_.end(),1);
        std::shuffle(bag_.begin(),bag_.end(),rng_);
    }
    std::mt19937 rng_;
    std::vector<int> bag_;
};