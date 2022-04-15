#include "main_cpp.h"
#include "bitfieldstreamer_cpp.h"

#include <iostream>

#define VAL_COUNT 7
#define BUFFER_SIZE 5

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
        std::vector<BitField> createBitFields()
        {
            std::vector<BitField> bfs(VAL_COUNT);
            bfs.emplace_back(
                BitField(SIZE_VAL0,&val0));
            bfs.emplace_back(
                BitField(SIZE_VAL1,&val1));
            bfs.emplace_back(
                BitField(SIZE_VAL2,&val2));
            bfs.emplace_back(
                BitField(SIZE_VAL3,&val3));
            bfs.emplace_back(
                BitField(SIZE_VAL4,(WORD_TYPE*)&val4));
            bfs.emplace_back(
                BitField(SIZE_VAL5,(WORD_TYPE*)&val5));
            bfs.emplace_back(
                BitField(SIZE_VAL6,(WORD_TYPE*)&val6));
            return bfs;
        }
        void printValues(void) const
        {
            using namespace std;
            cout << "Values:\n";
            cout << "Val0 " << (int)val0 << "\n";
            cout << "Val1 " << (int)val1 << "\n";
            cout << "Val2 " << (int)val2 << "\n";
            cout << "Val3 " << (int)val3 << "\n";
            cout << "Val4 " << val4 << "\n";
            cout << "Val5 " << val5 << "\n";
            cout << "Val6 " << val6 << "\n";
        }
        constexpr int checkValues(std::initializer_list<int> il) const
        {
            int errors = 0;
            int error = 0;
            auto it = il.begin();
            error = val0 == *it++;
            errors += !error;
            error = val1 == *it++;
            errors += !error;
            error = val2 == *it++;
            errors += !error;
            error = val3 == *it++;
            errors += !error;
            error = val4 == *it++;
            errors += !error;
            error = val5 == *it++;
            errors += !error;
            error = val6 == *it++;
            errors += !error;
            return errors;
        }
        constexpr int checkError(int const val,int const ref) const
        {
            return val != ref;
        }
        int checkPrintError(int const pos,int const val,int const ref)const
        {
            int const err = checkError(val,ref);
            using namespace std;
            cout << "Pos " << pos << " val " << val << " ref " << ref << " err " 
                << err << "\n";
            return err;
        }
        int checkPrintValues(std::initializer_list<int> il) const
        {
            using namespace std;
            cout << "Errors:\n";
            int errors = 0;
            int pos = 0;
            auto it = il.begin();
            errors += checkPrintError(pos++,val0,*it++);
            errors += checkPrintError(pos++,val1,*it++);
            errors += checkPrintError(pos++,val2,*it++);
            errors += checkPrintError(pos++,val3,*it++);
            errors += checkPrintError(pos++,val4,*it++);
            errors += checkPrintError(pos++,val5,*it++);
            errors += checkPrintError(pos++,val6,*it++);
            return errors;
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

constexpr void print_buffer(int const size, WORD_TYPE const * const buffer)
{
    printf("Buffer:\n");
    for(int i=0;i<size;i++)
    {
        printf("0x%02x\n",buffer[i]);
    }
}

int main(int argc __attribute__((unused)), char *argv[] __attribute__((unused)))
{
    using namespace std;
    auto storage = make_unique<WORD_TYPE[]>(BUFFER_SIZE);
    auto bfswo = 
        make_shared<BitFieldStreamerWrapper>(BUFFER_SIZE,storage.get());
    auto bfswd = 
        make_shared<BitFieldStreamerWrapper>(BUFFER_SIZE,storage.get());
    PruebaFields pfso = {VAL0,VAL1,VAL2,VAL3,VAL4,VAL5,VAL6};
    PruebaFields pfsd = {0,0,0,0,0,0,0};
    cout << "bitFields\n";
    BitFieldStreamer bfso(bfswo,pfso.createBitFields());
    BitFieldStreamer bfsd(bfswd,pfsd.createBitFields());
    cout << "Prueba cpp\n";
    pfso.printValues();
    print_buffer(BUFFER_SIZE,storage.get());
    bfso.writeToStream();
    print_buffer(BUFFER_SIZE,storage.get());
    bfsd.readFromStream();
    pfsd.printValues();
    pfsd.checkPrintValues({VAL0,VAL1,VAL2,VAL3,VAL4,VAL5,VAL6});
    return 0;
}