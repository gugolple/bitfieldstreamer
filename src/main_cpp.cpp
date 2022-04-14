#include "main_cpp.h"
#include "bitfieldstreamer_cpp.h"

#include <iostream>

#define VAL_COUNT 7

#define SIZE_VAL0 1
#define SIZE_VAL1 3
#define SIZE_VAL2 2
#define SIZE_VAL3 3
#define SIZE_VAL4 12
#define SIZE_VAL5 8
#define SIZE_VAL6 11

#define VAL0 1
#define VAL1 6
#define VAL2 0
#define VAL3 7
#define VAL4 3900
#define VAL5 195
#define VAL6 330

class PruebaFields{
    public:
        PruebaFields(){}
        PruebaFields(std::initializer_list<int> il){
            auto it = il.begin();
            val0 = *it++;
            val1 = *it++;
            val2 = *it++;
            val3 = *it++;
            val4 = *it++;
            val5 = *it++;
            val6 = *it++;
        }
        ~PruebaFields(){}
        std::vector<std::tuple<int,BitField>> createBitFields()
        {
            std::vector<std::tuple<int,BitField>> bfs(VAL_COUNT);
            bfs.emplace_back(
                std::tuple<int,BitField>(0,BitField(SIZE_VAL0,&val0)));
            bfs.emplace_back(
                std::tuple<int,BitField>(1,BitField(SIZE_VAL1,&val1)));
            bfs.emplace_back(
                std::tuple<int,BitField>(2,BitField(SIZE_VAL2,&val2)));
            bfs.emplace_back(
                std::tuple<int,BitField>(3,BitField(SIZE_VAL3,&val3)));
            bfs.emplace_back(
                std::tuple<int,BitField>(4,
                    BitField(SIZE_VAL4,(WORD_TYPE*)&val4)));
            bfs.emplace_back(
                std::tuple<int,BitField>(5,
                    BitField(SIZE_VAL5,(WORD_TYPE*)&val5)));
            bfs.emplace_back(
                std::tuple<int,BitField>(6,
                    BitField(SIZE_VAL6,(WORD_TYPE*)&val6)));
            return bfs;
        }
    private:
        unsigned char val0;
        unsigned char val1;
        unsigned char val2;
        unsigned char val3;
        unsigned short val4;
        unsigned short val5;
        unsigned short val6;
};

int main(int argc __attribute__((unused)), char *argv[] __attribute__((unused)))
{
    using namespace std;
    PruebaFields pfs = PruebaFields();
    cout << "Prueba Fields\n";
    vector<tuple<int,BitField>> bitFields = pfs.createBitFields();
    cout << "bitFields\n";
    BitFieldStreamer bfs(VAL_COUNT,bitFields);
    cout << "Prueba cpp\n";
    return 0;
}