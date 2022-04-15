#include "main_cpp.h"
#include "bitfieldstreamer_cpp.h"

#include <iostream>
#include <cstring>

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

#define ALL_SIZES {SIZE_VAL0,SIZE_VAL1,SIZE_VAL2,SIZE_VAL3,SIZE_VAL4,SIZE_VAL5,SIZE_VAL6}
#define ALL_VALS {VAL0,VAL1,VAL2,VAL3,VAL4,VAL5,VAL6}
#define ALL_VALS_ZERO {0,0,0,0,0,0,0}
#define OTHER_VALS {1,1,1,1,1,1,1}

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
        void printValues(PruebaFields const & other) const
        {
            using namespace std;
            cout << "Values:\n";
            cout << "Val0 "  << (int)val0 << ":" << (int)other.val0 << "\n";
            cout << "Val1 "  << (int)val1 << ":" << (int)other.val1 << "\n";
            cout << "Val2 "  << (int)val2 << ":" << (int)other.val2 << "\n";
            cout << "Val3 "  << (int)val3 << ":" << (int)other.val3 << "\n";
            cout << "Val4 "  << (int)val4 << ":" << (int)other.val4 << "\n";
            cout << "Val5 "  << (int)val5 << ":" << (int)other.val5 << "\n";
            cout << "Val6 "  << (int)val6 << ":" << (int)other.val6 << "\n";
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
        constexpr int checkValues(std::initializer_list<int> il) const
        {
            int errors = 0;
            auto it = il.begin();
            errors += checkError(val0,*it++);
            errors += checkError(val1,*it++);
            errors += checkError(val2,*it++);
            errors += checkError(val3,*it++);
            errors += checkError(val4,*it++);
            errors += checkError(val5,*it++);
            errors += checkError(val6,*it++);
            return errors;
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
    PruebaFields pfso = ALL_VALS;
    PruebaFields pfsd = ALL_VALS_ZERO;
    cout << "bitFields\n";
    BitFieldStreamer bfso(BUFFER_SIZE,storage.get(),pfso.createBitFields());
    BitFieldStreamer bfsd(BUFFER_SIZE,storage.get(),pfsd.createBitFields());
    cout << "Prueba cpp\n";
    print_buffer(BUFFER_SIZE,storage.get());
    bfso.writeToStream();
    print_buffer(BUFFER_SIZE,storage.get());
    bfsd.readFromStream();
    pfso.printValues(pfsd);
    pfsd.checkPrintValues(ALL_VALS);

    cout << "Reset positions\n";
    memset(storage.get(),0,sizeof(WORD_TYPE)*BUFFER_SIZE);
    print_buffer(BUFFER_SIZE,storage.get());
    bfso.resetPositionStream();
    bfsd.resetPositionStream();
    pfso = PruebaFields(ALL_VALS_ZERO);
    pfsd = PruebaFields(OTHER_VALS);
    pfsd.printValues(pfso);

    cout << "Second copy\n";
    bfsd.writeToStream();
    print_buffer(BUFFER_SIZE,storage.get());
    bfso.readFromStream();
    pfso.checkPrintValues(OTHER_VALS);
    pfsd.printValues(pfso);

    return 0;
}