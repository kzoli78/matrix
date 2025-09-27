#include <iostream>
#include <ctime>
#include <vector>
#include "matrix.h"
#include "huffman.h"

using std::cout;
using std::endl;
using std::string;
using std::vector;
using CMatrix = Matrix<float>;

#ifdef __unix__ 
	#include "text_linux.h"
#elif defined(_WIN32) || defined(WIN32)
	#include "text_windows.h"
#endif

void test_matrix() {

	vector<float> ma = {1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 6.0f, 7.0f, 8.0f, 9.0f};
	
	auto m1 = CMatrix(3, 3, ma);
	auto m2 = CMatrix::FromVector(2, ma);

	auto m3(m2);
	auto m4 = CMatrix::FromString(2, "ABCDEFGHIJ");

	auto m5 = m4;
	m4 += 1;

	m1.print();
	m2.print();
	m3.print();
	m4.print();
	m5.print();

	auto m6 = IdentityMatrix<float>(4);
	m6.print();

	vector<float> ma2 = {1,2,3,4,5,6};
	auto m7 = CMatrix(3, 2, ma2);
	
	m7.print();
	auto m8 = TransposeMatrix(m7);
	m8.print();

	vector<float> ma3 = {1,2,3,4,5,6,7,8,9};
	auto m9 = CMatrix(3, 3, ma3);
	m9.print();
	
	auto m10 = IdentityMatrix<float>(3);
	auto m11 = m9 + m10;
	auto m12 = m11 - m10;
	m10.print();
	m11.print();
	m12.print();
	m9.print();

	auto m13 = IdentityMatrix<float>(3);
	auto m14 = m13 + 3;
	m13.print();
	m14.print();

	vector<float> ma4 = {1,2,3,1.23,5,6,7,8,9};
	auto m15 = CMatrix(3, 3, ma4);
	auto m16 = InverseMatrix(m15);
	m15.print();
	m16.print();

	vector<float> ma5 = {1,2,3,1.23,5,6,7,8,9};
	auto m17 = CMatrix(3, 3, ma5);
	auto m18 = InverseMatrix(m17);
	auto m19 = m17 * m18;
	m17.print();
	m18.print();
	m19.print();

	vector<float> ma6 = {1,4,0,3,2,-1,1,5,0,4,1,4,3,5,9,2};
	auto m20 = CMatrix(4, 4, ma6);
	m20.print();

	vector<float> ma7 = {1,2,3,4,5,6,7,8};
	auto m21 = CMatrix(2, 4, ma7);
	vector<float> ma8 = {1,2,3,4,5,6,7,8,9,10,11,12};
	auto m22 = CMatrix(4, 3, ma8);
	auto m23 = m21 * m22;
	m21.print();
	m22.print();
	m23.print();
}

//-------------------------------------------------------------------------------
int main() {

	cout << "\033[H\033[2J\033[3J";
	srand(time(0));

//#define  __TEST_HUFFMAN__
#define  __TEST_MATRIX__
//#define  __ENCODE__
//#define  __TEST_ENCODE__

#ifdef __TEST_HUFFMAN__
    string text = encodable_text;

	// Ensure C++17 structured binding works
    auto [encoded, table] = huffman_encode(encodable_text);
    
    cout << "text: " << encodable_text << endl << endl;
    cout << "encoded: " << encoded << endl << endl;
    
    string serialized_table = serialize_table(table);
    cout << "Serialized Table: " << serialized_table << endl << endl;
    
    auto deserialized_table = deserialize_table(serialized_table);
    string decoded = huffman_decode(encoded, deserialized_table);
    cout << "Decoded: " << decoded << endl;

    cout << endl;
#endif

#ifdef __TEST_MATRIX__
	test_matrix();
#endif

#ifdef __ENCODE__
//	const TMatrixItem ma7[] = {1.0f, 5.0f, 3.0f, 2.0f, 11.0f, 8.0f, 4.0f, 24.0f, 21.0f};
//	const TMatrixItem ma7[] = {1.0f, 2.0f, 3.0f, 0.0f, 1.0f, 4.0f, 5.0f, 6.0f, 0.0f};


#ifdef __TEST_ENCODE__
	vector<float> ma7 = {1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 6.0f, 7.0f, 8.0f, 9.0f};
	CMatrix encoder(3, 3, ma7);
#else
	CMatrix encoder(3, 3);
	do {
		for (size_t j = 0; j < encoder.rows(); j++)
			for (size_t i = 0; i < encoder.cols(); i++)
				encoder(i, j) = (rand() % 300);
	} while (Determinant(encoder) == 0);
	
#endif //__TEST_ENCODE__
 
	string encoded = CMatrix::Mencode(encodable_text, encoder);
	
	CMatrix decoder = InverseMatrix(encoder);
	string decoded = CMatrix::Mdecode(encoded, decoder);

	cout << "Text:    " << encodable_text << endl << endl;
	cout << "Encoded: " << encoded << endl << endl;
	cout << "Decoded: " << decoded << endl;

#endif //__ENDODE__
	return 0;
}
