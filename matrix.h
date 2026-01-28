#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>
#include <stdexcept>
#include <iomanip>
#include <initializer_list>
#include <string>
#include <sstream>
#include <random>
#include <type_traits>
#include <cmath>

// Generic Matrix class template
template <typename T>
class Matrix {
private:
    size_t rows_, cols_;
    std::vector<T> data_;

public:
    // ---- Constructors ----
    Matrix() : rows_(0), cols_(0), data_() {}

    Matrix(size_t rows, size_t cols)
        : rows_(rows), cols_(cols), data_(rows * cols, T()) {}

    Matrix(size_t rows, size_t cols, const T* values, size_t size)
        : rows_(rows), cols_(cols), data_(values, values + size) {
        if (size != rows * cols) {
            throw std::runtime_error("Array size does not match matrix dimensions");
        }
    }

    Matrix(size_t rows, size_t cols, const std::vector<T>& values)
        : rows_(rows), cols_(cols), data_(values) {
        if (values.size() != rows * cols) {
            throw std::runtime_error("Vector size does not match matrix dimensions");
        }
    }

    Matrix(std::initializer_list<std::initializer_list<T>> list) {
        rows_ = list.size();
        cols_ = list.begin()->size();
        data_.reserve(rows_ * cols_);
        for (auto& row : list) {
            if (row.size() != cols_) {
                throw std::runtime_error("Initializer list has inconsistent row sizes");
            }
            data_.insert(data_.end(), row.begin(), row.end());
        }
    }

    // ---- Accessors ----
    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }

    T& operator()(size_t i, size_t j) {
        return data_[i * cols_ + j];
    }
    const T& operator()(size_t i, size_t j) const {
        return data_[i * cols_ + j];
    }

    // --- scalar (elementwise) operators ---

	Matrix operator+(const T& val) const {
		Matrix r(*this);
		for (auto& x : r.data_) x += val;
		return r;
	}

	Matrix operator-(const T& val) const {
		Matrix r(*this);
		for (auto& x : r.data_) x -= val;
		return r;
	}

	Matrix operator*(const T& val) const {
		Matrix r(*this);
		for (auto& x : r.data_) x *= val;
		return r;
	}

	Matrix operator/(const T& val) const {
		if (val == T{}) {
			throw std::runtime_error("Division by zero in Matrix::operator/.");
		}
		Matrix r(*this);
		for (auto& x : r.data_) x /= val;
		return r;
	}

	Matrix operator%(const T& val) const {
		if (val == T{}) {
			throw std::runtime_error("Modulo by zero in Matrix::operator%.");
		}
		Matrix r(*this);
		if constexpr (std::is_integral_v<T>) {
			for (auto& x : r.data_) x %= val;
		} else {
			for (auto& x : r.data_) x = std::fmod(x, val);
		}
		return r;
	}

	// --- compound assignment with scalar ---

	Matrix& operator+=(const T& val) {
		for (auto& x : data_) x += val;
		return *this;
	}

	Matrix& operator-=(const T& val) {
		for (auto& x : data_) x -= val;
		return *this;
	}

	Matrix& operator*=(const T& val) {
		for (auto& x : data_) x *= val;
		return *this;
	}

	Matrix& operator/=(const T& val) {
		if (val == T{}) {
			throw std::runtime_error("Division by zero in Matrix::operator/=.");
		}
		for (auto& x : data_) x /= val;
		return *this;
	}

	Matrix& operator%=(const T& val) {
		if (val == T{}) {
			throw std::runtime_error("Modulo by zero in Matrix::operator%=.");
		}
		if constexpr (std::is_integral_v<T>) {
			for (auto& x : data_) x %= val;
		} else {
			for (auto& x : data_) x = std::fmod(x, val);
		}
		return *this;
	}

    // ---- Operators ----
    Matrix<T> operator+(const Matrix<T>& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::runtime_error("Matrix dimensions must match for addition");
        }
        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] + other.data_[i];
        }
        return result;
    }

    Matrix<T> operator-(const Matrix<T>& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::runtime_error("Matrix dimensions must match for subtraction");
        }
        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] - other.data_[i];
        }
        return result;
    }

    Matrix<T> operator*(const Matrix<T>& other) const {
        if (cols_ != other.rows_) {
            throw std::runtime_error("Matrix multiplication dimension mismatch");
        }
        Matrix<T> result(rows_, other.cols_);
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t j = 0; j < other.cols_; ++j) {
                T sum{};
                for (size_t k = 0; k < cols_; ++k) {
                    sum += (*this)(i, k) * other(k, j);
                }
                result(i, j) = sum;
            }
        }
        return result;
    }

    Matrix<T> operator*(T scalar) const {
        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] * scalar;
        }
        return result;
    }

    // ---- Utility ----
    void print(std::ostream& os = std::cout) const {
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t j = 0; j < cols_; ++j) {
                os << std::setw(6) << (*this)(i, j) << " ";
            }
            os << "\n";
        }
        os << "\n";
    }

    // ---- Matrix utility functions ----
    friend Matrix<T> IdentityMatrix(size_t n) {
        Matrix<T> result(n, n);
        for (size_t i = 0; i < n; ++i) {
            result(i, i) = static_cast<T>(1);
        }
        return result;
    }

    friend Matrix<T> TransposeMatrix(const Matrix<T>& mat) {
        Matrix<T> result(mat.cols_, mat.rows_);
        for (size_t i = 0; i < mat.rows_; ++i) {
            for (size_t j = 0; j < mat.cols_; ++j) {
                result(j, i) = mat(i, j);
            }
        }
        return result;
    }

   // Minor matrix: remove row `row` and column `col`
	Matrix<T> MinorMatrix(size_t row, size_t col) const {
		if (rows_ != cols_) {
			throw std::runtime_error("MinorMatrix only defined for square matrices.");
		}
		if (rows_ <= 1) {
			throw std::runtime_error("Matrix too small for MinorMatrix.");
		}

		Matrix<T> result(rows_ - 1, cols_ - 1);

		size_t r_dst = 0;
		for (size_t r = 0; r < rows_; ++r) {
			if (r == row) continue;
			size_t c_dst = 0;
			for (size_t c = 0; c < cols_; ++c) {
				if (c == col) continue;
				result(r_dst, c_dst) = (*this)(r, c);
				++c_dst;
			}
			++r_dst;
		}
		return result;
	}

    // Factory: create matrix from vector (explicit rows & cols)
    static Matrix<T> FromVector(size_t rows, size_t cols, const std::vector<T>& values, int mode = 0) {
        Matrix<T> result(rows, cols);
        size_t len = std::min(values.size(), rows * cols);

        for (size_t i = 0; i < len; ++i) {
            if (mode == 0) {
                // row-major
                result.data_[i] = values[i];
            } else {
                // col-major
                size_t r = i % rows;
                size_t c = i / rows;
                result(r, c) = values[i];
            }
        }

        return result;
    }

    // Factory: create matrix from vector (rows given, cols auto-calculated)
    static Matrix<T> FromVector(size_t rows, const std::vector<T>& values, int mode = 0) {
        if (rows == 0) {
            throw std::runtime_error("Row count must be > 0");
        }

        size_t cols = (values.size() + rows - 1) / rows; // ceiling division
        Matrix<T> result(rows, cols);
        size_t len = std::min(values.size(), rows * cols);

        for (size_t i = 0; i < len; ++i) {
            if (mode == 0) {
                // row-major
                result.data_[i] = values[i];
            } else {
                // col-major
                size_t r = i % rows;
                size_t c = i / rows;
                result(r, c) = values[i];
            }
        }

        return result;
    }

    // ---- Factory: create matrix from string ----
    static Matrix<T> FromString(size_t rows, size_t cols, const std::string& text, int mode = 0) {
        Matrix<T> result(rows, cols);
        size_t len = std::min(text.size(), rows * cols);

        for (size_t i = 0; i < len; ++i) {
            if (mode == 0) {
                // row-major (default)
                result.data_[i] = static_cast<T>(text[i]);
            } else {
                // col-major
                size_t r = i % rows;
                size_t c = i / rows;
                result(r, c) = static_cast<T>(text[i]);
            }
        }

        return result;
    }

    // Factory: create matrix from string, auto-compute columns
    static Matrix<T> FromString(size_t rows, const std::string& text, int mode = 0) {
        if (rows == 0) {
            throw std::runtime_error("Row count must be > 0");
        }

        size_t cols = (text.size() + rows - 1) / rows; // ceiling division
        Matrix<T> result(rows, cols);
        size_t len = std::min(text.size(), rows * cols);

        for (size_t i = 0; i < len; ++i) {
            if (mode == 0) {
                // row-major (default)
                result.data_[i] = static_cast<T>(text[i]);
            } else {
                // col-major
                size_t r = i % rows;
                size_t c = i / rows;
                result(r, c) = static_cast<T>(text[i]);
            }
        }

        return result;
    }

    // ---- Convert matrix to std::string ----
    // (assumes elements are char codes if T is numeric)
    std::string ToString(int mode = 0) const {
        std::string result;
        result.reserve(rows_ * cols_);

        if (mode == 0) {
            // row-major
            for (size_t i = 0; i < rows_ * cols_; ++i) {
                result.push_back(static_cast<char>(data_[i]));
            }
        } else {
            // col-major
            for (size_t c = 0; c < cols_; ++c) {
                for (size_t r = 0; r < rows_; ++r) {
                    result.push_back(static_cast<char>((*this)(r, c)));
                }
            }
        }

        return result;
    }

    // ---- Convert matrix to std::vector<T> ----
    std::vector<T> ToVector(int mode = 0) const {
        std::vector<T> result;
        result.reserve(rows_ * cols_);

        if (mode == 0) {
            // row-major
            result.insert(result.end(), data_.begin(), data_.end());
        } else {
            // col-major
            for (size_t c = 0; c < cols_; ++c) {
                for (size_t r = 0; r < rows_; ++r) {
                    result.push_back((*this)(r, c));
                }
            }
        }

        return result;
    }

    // ---- Encoding/Decoding (data serialization) ----
    std::string Mencode() const {
        std::ostringstream oss;
        oss << rows_ << "x" << cols_ << ";";
        for (size_t i = 0; i < data_.size(); ++i) {
            oss << data_[i];
            if (i + 1 != data_.size())
                oss << ",";
        }
        return oss.str();
    }

    static Matrix<T> Mdecode(const std::string& str) {
        size_t xPos = str.find('x');
        size_t semiPos = str.find(';');
        if (xPos == std::string::npos || semiPos == std::string::npos) {
            throw std::runtime_error("Invalid encoded string format");
        }

        size_t rows = std::stoul(str.substr(0, xPos));
        size_t cols = std::stoul(str.substr(xPos + 1, semiPos - (xPos + 1)));
        std::string valuesStr = str.substr(semiPos + 1);

        std::vector<T> values;
        std::istringstream iss(valuesStr);
        std::string token;
        while (std::getline(iss, token, ',')) {
            std::istringstream valStream(token);
            T value;
            valStream >> value;
            values.push_back(value);
        }

        if (values.size() != rows * cols) {
            throw std::runtime_error("Decoded values do not match matrix dimensions");
        }

        return Matrix<T>(rows, cols, values);
    }

    // ---- String encoding/decoding with matrix ----
    static std::string Mencode(const std::string& text, const Matrix<T>& encoder) {
        // Convert chars to numeric values
        std::vector<T> input(text.begin(), text.end());

        // Pad to multiple of encoder.cols()
        while (input.size() % encoder.cols() != 0) {
            input.push_back(0);
        }

        Matrix<T> inputMatrix(input.size() / encoder.cols(), encoder.cols(), input);

        // Apply encoding
        Matrix<T> encoded = inputMatrix * encoder;

        // Serialize
        return encoded.Mencode();
    }

    static std::string Mdecode(const std::string& encodedStr, const Matrix<T>& decoder) {
        Matrix<T> encoded = Mdecode(encodedStr);

        // Apply decoding
        Matrix<T> decoded = encoded * decoder;

        // Convert back to string
        std::string result;
        for (size_t i = 0; i < decoded.rows(); ++i) {
            for (size_t j = 0; j < decoded.cols(); ++j) {
                char c = static_cast<char>(std::round(decoded(i, j)));
                if (c != '\0') {
                    result.push_back(c);
                }
            }
        }
        return result;
    }
};

// Create identity matrix
template<typename T>
Matrix<T> IdentityMatrix(size_t n) {
    Matrix<T> result(n, n);
    for (size_t i = 0; i < n; ++i) {
        result(i, i) = T{1};
    }
    return result;
}

// Transpose
template<typename T>
Matrix<T> TransposeMatrix(const Matrix<T>& mat) {
    Matrix<T> result(mat.cols(), mat.rows());
    for (size_t r = 0; r < mat.rows(); ++r) {
        for (size_t c = 0; c < mat.cols(); ++c) {
            result(c, r) = mat(r, c);
        }
    }
    return result;
}

// Determinant (recursive LU)
template<typename T>
T Determinant(const Matrix<T>& mat) {
    if (mat.rows() != mat.cols()) {
        throw std::runtime_error("Determinant requires square matrix.");
    }

    size_t n = mat.rows();
    if (n == 0) return T{1};
    if (n == 1) return mat(0, 0);

    // Másolatot készítünk, mert az LU felbontás módosítja az értékeket
    Matrix<T> temp = mat;
    T det = 1;
    int pivot_count = 0;

    for (size_t i = 0; i < n; ++i) {
        // Főelemkiválasztás (pivoting) a stabilitásért
        size_t pivot = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (std::abs(temp(j, i)) > std::abs(temp(pivot, i))) {
                pivot = j;
            }
        }

        // Ha a főelem 0, a mátrix szinguláris
        if (std::abs(temp(pivot, i)) < 1e-9) {
            return T{0};
        }

        // Sorcsere, ha szükséges
        if (pivot != i) {
            for (size_t k = 0; k < n; ++k) {
                std::swap(temp(i, k), temp(pivot, k));
            }
            pivot_count++;
        }

        // Gauss-elimináció
        for (size_t j = i + 1; j < n; ++j) {
            T factor = temp(j, i) / temp(i, i);
            for (size_t k = i + 1; k < n; ++k) {
                temp(j, k) -= factor * temp(i, k);
            }
        }

        // A determináns a főátló elemeinek szorzata
        det *= temp(i, i);
    }

    // Sorcserék miatti előjelváltás korrekciója
    return (pivot_count % 2 == 0) ? det : -det;
}

// Inverse using Gauss-Jordan method
template<typename T>
Matrix<T> InverseMatrix(const Matrix<T>& mat) {
    if (mat.rows() != mat.cols()) {
        throw std::runtime_error("Inverse requires square matrix.");
    }

    size_t n = mat.rows();
    // Létrehozunk egy kiterjesztett mátrixot [A | I]
    Matrix<T> augmented = mat;
    Matrix<T> inverse = IdentityMatrix<T>(n);

    for (size_t i = 0; i < n; ++i) {
        // Főelemkiválasztás (Pivoting) a numerikus stabilitásért
        size_t pivot = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (std::abs(augmented(j, i)) > std::abs(augmented(pivot, i))) {
                pivot = j;
            }
        }

        // Ellenőrizzük, hogy szinguláris-e a mátrix
        if (std::abs(augmented(pivot, i)) < 1e-9) {
            throw std::runtime_error("Matrix is singular, no inverse exists.");
        }

        // Sorcsere mindkét mátrixban
        if (pivot != i) {
            for (size_t k = 0; k < n; ++k) {
                std::swap(augmented(i, k), augmented(pivot, k));
                std::swap(inverse(i, k), inverse(pivot, k));
            }
        }

        // Normalizálás: a főátlón lévő elemet 1-re hozzuk
        T divisor = augmented(i, i);
        for (size_t k = 0; k < n; ++k) {
            // A főátló előtti elemekkel már nem kell foglalkozni (azok 0-k)
            augmented(i, k) /= divisor;
            inverse(i, k) /= divisor;
        }

        // Eliminálás: a többi sorban nullázzuk az adott oszlopot
        for (size_t j = 0; j < n; ++j) {
            if (i != j) {
                T factor = augmented(j, i);
                for (size_t k = 0; k < n; ++k) {
                    augmented(j, k) -= factor * augmented(i, k);
                    inverse(j, k) -= factor * inverse(i, k);
                }
            }
        }
    }

    return inverse;
}


// Typedef for float matrix
using CMatrix = Matrix<float>;


#endif // MATRIX_H
