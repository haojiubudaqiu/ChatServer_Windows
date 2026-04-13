#ifndef TIMESTAMP_H
#define TIMESTAMP_H

#include <stdint.h>

class Timestamp
{
public:
    Timestamp();
    explicit Timestamp(int64_t microSeconds);
    
    int64_t microSecondsSinceEpoch() const { return microSecondsSinceEpoch_; }
    double seconds() const { return microSecondsSinceEpoch_ / 1000000.0; }
    
    static Timestamp now();
    
private:
    int64_t microSecondsSinceEpoch_;
};

#endif