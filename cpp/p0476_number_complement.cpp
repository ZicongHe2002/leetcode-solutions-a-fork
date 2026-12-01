class Solution {
public:
    int findComplement(int num) {
        const unsigned int value = static_cast<unsigned int>(num);
        unsigned int power = 1U;
        while (power <= value) power <<= 1;
        return static_cast<int>((power - 1U) ^ value);
    }
};
