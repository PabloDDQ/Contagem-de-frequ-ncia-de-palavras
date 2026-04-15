#ifndef RNG_H
#define RNG_H

class LCG {
private:
    long long seed;

public:
    LCG(long long s);
    int next();
};

class XorShift {
private:
    unsigned int x;

public:
    XorShift(unsigned int seed);
    int next();
};

#endif