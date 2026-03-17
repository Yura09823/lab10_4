#include "pch.h"
#include "CppUnitTest.h"

#include "../lab10_4/lab10_4.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MatrixTests {
    TEST_CLASS(MatrixOperationTests) {
public:
    TEST_METHOD(TestMultiply) {
        const char* fA = "a.txt";
        const char* fB = "b.txt";
        const char* fR = "res.txt";

        ofstream fa(fA);
        fa << "1 2" << endl << "2.0 3.0" << endl;
        fa.close();

        ofstream fb(fB);
        fb << "2 1" << endl << "4.0" << endl << "5.0" << endl;
        fb.close();

        MultiplyMatrices(fA, fB, fR);

        double result = GetElement(fR, 0, 0);
        Assert::AreEqual(23.0, result, 0.0001);

        remove(fA); remove(fB); remove(fR);
    }
    };
}