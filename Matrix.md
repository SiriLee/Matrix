# C++实现矩阵类

### 前言

用C++实现一个功能全面的矩阵运算库！这个库不仅支持基本的矩阵运算，还包含了线性代数中许多重要概念的实现，如行列式计算、矩阵求逆、解线性方程组等。

### 一、整体设计框架

#### 设计思路

一个完整的矩阵库应该包含以下几个核心模块：

```
矩阵库 = 数据存储 + 基本运算 + 线性代数算法 + 类型检查
```

我按照这个思路设计了`Matrix`类，它具有以下特点：

- **双精度浮点数存储**：使用`std::vector<std::vector<double>>`作为底层数据结构
- **完整的运算符重载**：支持直观的矩阵运算语法
- **丰富的线性代数算法**：从基本的转置、乘法到复杂的求逆、解方程组
- **多种类型检查**：可以判断矩阵是否对称、正交、正定等特性
- **异常安全**：对非法操作提供明确的错误提示

### 二、核心数据结构与构造函数

#### 1. 类声明与数据成员

```cpp
class Matrix {
private:
    // 数据成员
    std::vector<std::vector<double>> data;
    int rows;
    int cols;

    // 私有辅助方法
    void avoidEmpty() const; // 矩阵为空时抛出错误
    void swapRows(int row1, int row2);
    void scaleRow(int row, double scalar);
    void addScaledRow(int targetRow, int sourceRow, double scalar);
    
    // ... 其他私有方法
public:
    // 构造函数和析构函数
    Matrix();
    Matrix(int rows, int cols);
    Matrix(int rows, int cols, double initValue);
    Matrix(const std::vector<std::vector<double>>& values);
    Matrix(const Matrix& other);
    Matrix(Matrix&& other) noexcept;
    ~Matrix() = default;
    
    // ... 其他公共方法
};
bool equalsZero(double num, double epsilon = 1e-10);
// ... 其他非成员方法
```

这里采用了**RAII（资源获取即初始化）**原则，通过构造函数确保矩阵对象始终处于有效状态。私有辅助方法用于实现高斯消元等算法中的行操作。

其中`equalsZero`函数处理浮点数精度问题，避免因舍入误差导致的错误判断：

```cpp
inline bool equalsZero(double num, double epsilon) {
    return std::abs(num) < epsilon;
}
```

#### 2. 多种构造函数实现

```cpp
// 默认构造函数：创建空矩阵
Matrix::Matrix() : rows{0}, cols{0} {}

// 指定大小的构造函数：初始化为0
Matrix::Matrix(int rows, int cols) : Matrix{rows, cols, 0.0} {}

// 指定大小和初始值的构造函数
Matrix::Matrix(int rows, int cols, double initValue) 
    : rows{rows}, cols{cols} {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument{"Matrix dimensions must be positive"};
    }
    data.resize(rows, std::vector<double>(cols, initValue));
}

// 从二维向量初始化的构造函数
Matrix::Matrix(const std::vector<std::vector<double>>& values) {
    if (values.empty() || values[0].empty()) {
        rows = 0; cols = 0; return;
    }
    rows = static_cast<int>(values.size());
    cols = static_cast<int>(values[0].size());
    // 检查所有行是否有相同的列数
    for (int i = 1; i < rows; i++) {
        if (static_cast<int>(values[i].size()) != cols) {
            throw std::invalid_argument{
                "All rows must have the same number of columns in a matrix"
            };
        }
    }
    data = values;
}

// 拷贝构造函数
Matrix::Matrix(const Matrix& other)
    : rows{ other.rows }, cols{ other.cols }, 
	data{ other.data } {
}

// 移动构造函数
Matrix::Matrix(Matrix&& other) noexcept
    : rows{ other.rows }, cols{ other.cols }, 
	data{ std::move(other.data) } {
}
```

这里提供了多种构造方式，特别是从`std::vector`初始化的构造函数，提供了极大的灵活性。注意其中对输入数据的验证，这是保证库健壮性的关键。

#### 3.基本访问器

```cpp
inline int Matrix::getRows() const { return rows; }

inline int Matrix::getCols() const { return cols; }

// 类型转换运算符
inline Matrix::operator std::vector<std::vector<double>>() const {
    return data;
}

// 元素访问运算符(声明)
double& operator()(int row, int col);
const double& operator()(int row, int col) const;
```

#### 4.核心私有辅助方法

```cpp
// 空矩阵抛出异常
inline void Matrix::avoidEmpty() const {
    if (isEmpty()) {
        throw std::domain_error{ "The matrix is empty" };
    }
}

// 初等行变换
void Matrix::swapRows(int row1, int row2) {
    if (row1 < 0 || row1 >= rows || row2 < 0 || row2 >= rows) {
        throw std::out_of_range{ "Row index out of range" };
    }
    if (row1 == row2) return;
    std::swap(data[row1], data[row2]);
}

void Matrix::scaleRow(int row, double scalar) {
    if (row < 0 || row >= rows) {
        throw std::out_of_range{ "Row index out of range" };
    }
    for (int j = 0; j < cols; j++) {
        data[row][j] *= scalar;
    }
}

void Matrix::addScaledRow(int targetRow, int sourceRow, double scalar) {
    if (targetRow < 0 || targetRow >= rows
        || sourceRow < 0 || sourceRow >= rows) {
        throw std::out_of_range{ "Row index out of range" };
    }
    for (int j = 0; j < cols; j++) {
        data[targetRow][j] += data[sourceRow][j] * scalar;
    }
}
```

### 三、基本运算与运算符重载

#### 1.赋值运算符

与构造函数类似，我还定义了拷贝赋值运算符、移动赋值运算符：

```cpp
// 拷贝赋值
Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        data = other.data;
    }
    return *this;
}

// 移动赋值
Matrix& Matrix::operator=(Matrix&& other) noexcept {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        data = std::move(other.data);
    }
    return *this;
}
```

#### 2. 算术运算符重载

为了让矩阵运算更直观，我重载了基本的算术运算符：

```cpp
// 矩阵加法
Matrix Matrix::operator+(const Matrix& other) const {
    avoidEmpty();
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument{
            "Matrix dimensions must match for addition"
        };
    }
    Matrix result{rows, cols};
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result(i, j) = data[i][j] + other.data[i][j];
        }
    }
    return result;
}

// 矩阵减法
Matrix Matrix::operator-(const Matrix& other) const {
    avoidEmpty();
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument{ 
            "Matrix dimensions must match for subtraction" 
        };
    }
    Matrix result{ rows, cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result(i, j) = data[i][j] - other.data[i][j];
        }
    }
    return result;
}

// 矩阵乘法
Matrix Matrix::operator*(const Matrix& other) const {
    avoidEmpty();
    if (cols != other.rows) {
        throw std::invalid_argument{
            "Matrix dimensions must match for multiplication"
        };
    }
    Matrix result{rows, other.cols};
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < cols; k++) {
                sum += data[i][k] * other.data[k][j];
            }
            result(i, j) = sum;
        }
    }
    return result;
}

// 矩阵数乘
Matrix Matrix::operator*(const Matrix& other) const {
    avoidEmpty();
    if (cols != other.rows) {
        throw std::invalid_argument{ 
            "Matrix dimensions must match for multiplication" 
        };
    }
    Matrix result{ rows, other.cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < cols; k++) {
                sum += data[i][k] * other.data[k][j];
            }
            result(i, j) = sum;
        }
    }
    return result;
}

// 非成员矩阵数乘
Matrix operator*(double scalar, const Matrix& matrix) {
    return matrix * scalar;
}
```

这些运算符重载使得我们可以像使用基本类型一样使用矩阵：

```cpp
Matrix A{ 2, 2, 1.0 };  // 2x2矩阵，所有元素为1.0
Matrix B{ 2, 2, 2.0 };  // 2x2矩阵，所有元素为2.0
Matrix C = A + B;     // 矩阵加法
Matrix D = A * B;     // 矩阵乘法
```

#### 3.复合赋值运算符

```cpp
Matrix& Matrix::operator+=(const Matrix& other) {
    *this = *this + other;
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
    *this = *this - other;
    return *this;
}

Matrix& Matrix::operator*=(const Matrix& other) {
    *this = *this * other;
    return *this;
}

Matrix& Matrix::operator*=(double scalar) {
    *this = *this * scalar;
    return *this;
}
```

#### 4.比较运算符

```cpp
bool Matrix::operator==(const Matrix& other) const {
    avoidEmpty();
    if (rows != other.rows || cols != other.cols) {
        return false;
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (!equalsZero(data[i][j] - other.data[i][j])) {
                return false;
            }
        }
    }
    return true;
}

bool Matrix::operator!=(const Matrix& other) const {
    return !(*this == other);
}
```

#### 5. 访问运算符

使用`operator()`进行矩阵元素的访问，比使用`operator[]`更直观，因为矩阵需要两个索引：

```cpp
double& Matrix::operator()(int row, int col) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range{"Matrix index out of range"};
    }
    return data[row][col];
}

const double& Matrix::operator()(int row, int col) const {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range{"Matrix index out of range"};
    }
    return data[row][col];
}
```

为保持两个函数结构的一致性，const版本选择返回` const double& `，当然选择直接返回` double `同样正确。

### 四、核心线性代数算法

#### 1.基本矩阵操作和变换

##### 基本矩阵操作

```cpp
// 子矩阵：排除特定元素
Matrix Matrix::getSubMatrix(int excludedRow, int excludedCol) const {
    if (excludedRow < 0 || excludedRow >= rows ||
        excludedCol < 0 || excludedCol >= cols) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    if (rows == 1 && cols == 1) return Matrix{};
    Matrix sub{ rows - 1, cols - 1 };
    int subRow = 0;
    for (int i = 0; i < rows; i++) {
        if (i == excludedRow) continue;
        int subCol = 0;
        for (int j = 0; j < cols; j++) {
            if (j == excludedCol) continue;
            sub(subRow, subCol) = data[i][j];
            subCol++;
        }
        subRow++;
    }
    return sub;
}

// 子矩阵：指定行列范围
Matrix Matrix::getSubMatrix(int startRow, int endRow, 
                            int startCol, int endCol) const {
    if (startRow < 0 || endRow >= rows || startRow > endRow ||
        startCol < 0 || endCol >= cols || startCol > endCol) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    Matrix sub{ endRow - startRow + 1, endCol - startCol + 1 };
    int subRow = 0;
    for (int i = startRow; i <= endRow; i++) {
        int subCol = 0;
        for (int j = startCol; j <= endCol; j++) {
            sub(subRow, subCol) = data[i][j];
            subCol++;
        }
        subRow++;
    }
    return sub;
}

// 行数相同的两矩阵合并
Matrix Matrix::combine(const Matrix& other) const {
    if (isEmpty()) return other;
    if (rows != other.rows) {
        throw std::invalid_argument{ 
            "The rows of matrices need to be identical" 
        };
    }
    Matrix result{ rows, cols + other.cols };
    for (int i = 0; i < rows; i++) {
        int j = 0;
        for (int k = 0; k < cols; k++) {
            result(i, j++) = data[i][k];
        }
        for (int k = 0; k < other.cols; k++) {
            result(i, j++) = other.data[i][k];
        }
    }
    return result;
}
```

##### 基本矩阵变换

基本矩阵变换包括：化为行阶梯型行列式、化为简化的阶梯型行列式，采用**高斯消元法**对原矩阵进行初等行变换：

```cpp
// 行阶梯型
Matrix Matrix::echelonForm() const {
    avoidEmpty();
    if (isEchelonForm()) return *this;
    Matrix result{ *this };
    
    // 高斯消元法过程
    int topRow = 0;
    for (int j = 0; j < cols && topRow < rows; j++) {
        // 寻找主元
        int pivotRow = -1;
        for (int i = topRow; i < rows; i++) {
            if (!equalsZero(result(i, j))) {
                pivotRow = i;
                break;
            }
        }
        if (pivotRow == -1) continue;
        
        // 行交换（如果需要）
        if (pivotRow != topRow) result.swapRows(topRow, pivotRow);
        
        // 消去下方元素
        for (int i = topRow + 1; i < rows; i++) {
            if (equalsZero(result(i, j))) continue;
            double scalar = -result(i, j) / result(topRow, j);
            result.addScaledRow(i, topRow, scalar);
        }
        topRow++;
    }
    return result;
}

// 简化行阶梯形
Matrix Matrix::reducedEchelonForm() const {
    avoidEmpty();
    if (isReducedEchelonForm()) return *this;
    // 先化为阶梯型
    Matrix result{ echelonForm() };
    
    // 从尾行开始遍历
    for (int i = rows - 1; i >= 0; i--) {
        // 寻找主元
        int pivotCol = -1;
        for (int j = 0; j < cols; j++) {
            if (!equalsZero(result(i, j))) {
                pivotCol = j;
                break;
            }
        }
        if (pivotCol == -1) continue;
        
        // 主元化为1
        double pivotValue = result(i, pivotCol);
        if (!equalsZero(pivotValue - 1.0)) {
            result.scaleRow(i, 1.0 / pivotValue);
            result(i, pivotCol) = 1.0;
        }
        
        // 消去同列元素
        for (int r = 0; r < rows; r++) {
            double factor = result(r, pivotCol);
            if (r == i || equalsZero(factor)) continue;
            result.addScaledRow(r, i, -factor);
            if (equalsZero(result(r, pivotCol))) {
                result(r, pivotCol) = 0.0;
            }
        }
    }
    return result;
}
```

##### 工具函数

```cpp
// 获取行向量
Matrix Matrix::getRowVector(int row) const {
    if (row < 0 || row >= rows) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    Matrix result{ 1, cols };
    for (int i = 0; i < cols; i++) {
        result(0, i) = data[row][i];
    }
    return result;
}

// 获取列向量
Matrix Matrix::getColVector(int col) const {
    if (col < 0 || col >= cols) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    Matrix result{ rows, 1 };
    for (int i = 0; i < rows; i++) {
        result(i, 0) = data[i][col];
    }
    return result;
}
```

#### 2. 行列式计算

行列式计算同样采用**高斯消元法**将矩阵化为上三角矩阵，然后将对角线元素相乘，注意行列式正负的变化：

```cpp
double Matrix::determinant() const {
    if (!isSquare()) {
        throw std::domain_error{
            "Determinant is only defined for square matrices"
        };
    }
    int sign = 1;
    Matrix upperTri{*this};
    int topRow = 0;
    
    // 高斯消元过程
    for (int j = 0; j < cols && topRow < rows; j++) {
        // 寻找主元
        int pivotRow = -1;
        for (int i = topRow; i < rows; i++) {
            if (!equalsZero(upperTri(i, j))) {
                pivotRow = i;
                break;
            }
        }
        if (pivotRow == -1) continue;
        
        // 行交换（如果需要）
        if (pivotRow != topRow) {
            upperTri.swapRows(topRow, pivotRow);
            sign = -sign;
        }
        
        // 消去下方元素
        for (int i = topRow + 1; i < rows; i++) {
            if (equalsZero(upperTri(i, j))) continue;
            double scalar = -upperTri(i, j) / upperTri(topRow, j);
            upperTri.addScaledRow(i, topRow, scalar);
        }
        topRow++;
    }
    
    // 计算对角线乘积
    double result = sign;
    for (int i = 0; i < rows; i++) {
        result *= upperTri.data[i][i];
    }
    return result;
}
```

#### 3.伴随矩阵

伴随矩阵根据其定义实现：

```cpp
Matrix Matrix::adjugate() const {
    if (!isSquare()) {
        throw std::domain_error{ 
            "Adjugate is only defined for square matrices" 
        };
    }
    Matrix result{ rows, cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Matrix sub{ getSubMatrix(i, j) };
            // 求代数余子式
            double algeCofactor = ((i + j) % 2 ? -1.0 : 1.0) 
                * sub.determinant();
            // 伴随矩阵定义
            result(j, i) = algeCofactor;
        }
    }
    return result;
}
```

#### 4. 矩阵求逆

矩阵求逆通过**初等变换法**实现：

```cpp
Matrix Matrix::inverse() const {
    if (!isSquare()) {
        throw std::domain_error{
            "Inverse is only defined for square matrices"
        };
    }
    
    // 创建增广矩阵 [A|I]
    Matrix identityMatrix{identity(rows)};
    Matrix augmented{combine(identityMatrix)};
    
    // 化为简化行阶梯形
    Matrix reduced{augmented.reducedEchelonForm()};
    
    // 检查左边部分是否变为单位矩阵
    Matrix leftPart{reduced.getSubMatrix(0, rows - 1, 0, cols - 1)};
    if (leftPart != identityMatrix) {
        throw std::domain_error{
            "Matrix is singular and cannot be inverted"
        };
    }
    
    // 返回右边部分（即逆矩阵）
    return reduced.getSubMatrix(0, rows - 1, cols, reduced.cols - 1);
}
```

#### 4.矩阵转置

```cpp
Matrix Matrix::transpose() const {
    avoidEmpty();
    Matrix result{ cols, rows };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) 
            result(j, i) = data[i][j];
    }
    return result;
}
```

#### 5.矩阵的秩

将矩阵通过初等行变换化为行阶梯型，计算阶梯型矩阵非零行的个数：

```cpp
int Matrix::rank() const {
    avoidEmpty();
    // 行阶梯型
    Matrix echelon{ echelonForm() };
    int r = 0;
    for (int i = 0; i < rows; i++) {
        bool isZeroRow = true;
        for (int j = 0; j < cols; j++) {
            // 非零元素
            if (!equalsZero(echelon(i, j))) {
                isZeroRow = false;
                break;
            }
        }
        if (isZeroRow) break;
        // 非零行
        r++;
    }
    return r;
}
```

#### 6. 解线性方程组

这是库中最复杂的算法之一，支持齐次和非齐次线性方程组的求解：

##### 齐次线性方程组

方程：` Ax = 0 `；返回形式：` (x1 ... xn) `（基础解系矩阵）。

求解齐次线性方程组可以视为求解方程组` Ax = b `，其中` b = 0 `，从而转化为非齐次线性方程组的求解：

```cpp
Matrix Matrix::solve() const {
    avoidEmpty();
    // Ax = b (b = 0)
    Matrix result{ solve(Matrix{ rows, 1, 0.0 }) };
    // 唯一解x = 0，返回x
    if (result.cols <= 1) return result;
    // 无穷解(x0 | x1 x2 ... xn)：舍弃特解x0 = 0，只取右侧的基础解系矩阵
    return result.getSubMatrix(0, result.rows - 1, 1, result.cols - 1);
}
```

##### 非齐次线性方程组

方程：` Ax = b `；返回形式：` (x0 | x1 ... xn) `（特解 + 基础解系）

```cpp
// 非齐次线性方程组 Ax = b
Matrix Matrix::solve(const Matrix& other) const {
    avoidEmpty();
    if (!other.isVector() || rows != other.rows) {
        throw std::invalid_argument{
            "The argument matrix must be a vector with the same rows"
        };
    }
    
    // 构造增广矩阵A~并化为简化行阶梯形A~'
    Matrix augmentedReduced{combine(other).reducedEchelonForm()};
    int r = augmentedReduced.rank(); // 增广矩阵A~的秩
    Matrix reducedEchelon{
        augmentedReduced.getSubMatrix(0, rows - 1, 0, cols - 1)
    }; // A的简化阶梯型A'(保证相同的初等行变换)
    
    // 检查是否有解
    if (reducedEchelon.rank() < r) return Matrix{}; // 无解
    
    Matrix b{augmentedReduced.getColVector(cols)}; // 变换后的b'
    if (r == cols) return b; // 唯一解
    
    // 找出非自由未知量(主元列)
    std::set<int> leadingUnknowns{};
    int colIndex = -1;
    for (int i = 0; i < rows; i++) {
        bool isZeroRow = true;
        for (int j = colIndex + 1; j < cols; j++) {
            if (!equalsZero(reducedEchelon(i, j))) {
                leadingUnknowns.insert(colIndex = j);
                isZeroRow = false;
                break;
            }
        }
        if (isZeroRow) break;
    }
    
    // 构造特解向量
    Matrix result{b.getSolutionVector(cols, leadingUnknowns)};
    
    // 添加基础解系
    for (int j = 0; j < cols; j++) {
        // 提取自由未知量所在列
        if (leadingUnknowns.find(j) != leadingUnknowns.end()) continue;
        Matrix colVector{reducedEchelon.getColVector(j)};
        // 构造基础解系向量
        Matrix solutionVector{
            colVector.getSolutionVector(j, cols, leadingUnknowns)
        };
        result = result.combine(solutionVector);
    }
    
    return result;
}
```

##### 构造解向量（私有方法）

由增广矩阵的特定列向量(可能需要传入索引)，根据解向量的长度、非自由未知量(索引)的集合，构造特解向量或基础解系向量。

其本质就是：**自由未知量带入特定的值，如` (0 0 ... 0),(1 0 ... 0),(0 ... 1 ... 0) `，求方程组的的解**：

```cpp
// 特解向量：带入(0 0 ... 0)
Matrix Matrix::getSolutionVector(int len, 
					const std::set<int>& leadingUnknowns) const {
    if (!isVector()) {
        throw std::domain_error{ "The matrix must be a vector" };
    }
    Matrix result{ len, 1 };
    int row = 0;
    for (int i = 0; i < len; i++) {
        if (leadingUnknowns.find(i) != leadingUnknowns.end()) {
            if (row >= rows) {
                throw std::invalid_argument{ 
                    "The set of leading unknowns is unreasonable" 
                };
            }
            // 非自由未知量求值
            result(i, 0) = data[row][0];
            row++;
            continue;
        }
        // 自由未知量取0
        result(i, 0) = 0.0;
    }
    return result;
}

// 基础解系向量：带入(0 ... 1 ... 0)
Matrix Matrix::getSolutionVector(int index, int len, 
					const std::set<int>& leadingUnknowns) const {
    if (!isVector()) {
        throw std::domain_error{ "The matrix must be a vector" };
    }
    if (index < 0 || index >= len) {
        throw std::invalid_argument{ 
            "The index of unknown is out of range" 
        };
    }
    Matrix result{ len, 1 };
    int row = 0;
    for (int i = 0; i < len; i++) {
        if (leadingUnknowns.find(i) != leadingUnknowns.end()) {
            if (row >= rows || i == index) {
                throw std::invalid_argument{ 
                    "The set of leading unknowns is unreasonable" 
                };
            }
            // 非自由未知量求值
            result(i, 0) = -data[row][0];
            row++;
            continue;
        }
        // 自由未知量取值(1或0)
        if (i == index) result(i, 0) = 1.0;
        else result(i, 0) = 0.0;
    }
    return result;
}
```

#### 7.方阵幂次

```cpp
Matrix Matrix::pow(int exponent) const {
    if (!isSquare()) {
        throw std::domain_error{ 
            "Power is only defined for square matrices" 
        };
    }
    // 零次幂为单位矩阵
    if (exponent == 0) return identity(rows);
    Matrix base{};
    // 负数次幂取逆矩阵
    if (exponent < 0) {
        base = inverse();
        exponent = -exponent;
    } else base = *this;
    // 快速幂算法
    Matrix result{ identity(rows) };
    while (exponent) {
        if (exponent & 1) result *= base;
        exponent >>= 1;
        base *= base;
    }
    return result;
}
```

#### 8.内积

内积只适用于列向量：

```cpp
double Matrix::dotProduct(const Matrix& other) const {
    if (!isVector() || !other.isVector() || rows != other.rows) {
        throw std::invalid_argument{ 
            "Matrices must be column vectors of the same length" 
        };
    }
    double result = 0.0;
    for (int i = 0; i < rows; i++) {
        result += data[i][0] * other.data[i][0];
    }
    return result;
}
```

#### 9.矩阵的迹

```cpp
double Matrix::trace() const {
    if (!isSquare()) {
        throw std::domain_error{ 
            "Trace is only defined for square matrices" 
        };
    }
    double result = 0.0;
    for (int i = 0; i < rows; i++) {
        result += data[i][i];
    }
    return result;
}
```

### 五、特殊矩阵与属性检查

#### 1. 特殊矩阵生成

```cpp
// 单位矩阵
Matrix Matrix::identity(int size) {
    if (size <= 0) {
        throw std::invalid_argument{"Invalid size for matrix"};
    }
    Matrix result{size, size, 0.0};
    for (int i = 0; i < size; i++) {
        result(i, i) = 1.0;
    }
    return result;
}

// 零矩阵
Matrix Matrix::zeros(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument{"Invalid size for matrix"};
    }
    return Matrix{rows, cols, 0.0};
}

// 全1矩阵
Matrix Matrix::ones(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument{"Invalid size for matrix"};
    }
    return Matrix{rows, cols, 1.0};
}
```

#### 2. 矩阵属性检查

库中实现了多种矩阵属性检查方法：

```cpp
inline bool Matrix::isEmpty() const {
    return rows == 0 || cols == 0;
}

inline bool Matrix::isSquare() const {
    return !isEmpty() && rows == cols;
}

// 列向量
inline bool Matrix::isVector() const {
    return cols == 1;
}

// 零矩阵
bool Matrix::isZeroMatrix() const {
    if (isEmpty()) return false;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (!equalsZero(data[i][j])) return false;
        }
    }
    return true;
}

// 奇异矩阵
bool Matrix::isSingular() const {
    if (!isSquare()) return false;
    return equalsZero(determinant());
}

// 对称矩阵
bool Matrix::isSymmetric() const {
    if (!isSquare()) return false;
    for (int i = 0; i < rows; i++) {
        for (int j = i + 1; j < cols; j++) {
            if (!equalsZero(data[i][j] - data[j][i])) {
                return false;
            }
        }
    }
    return true;
}

// 对角矩阵
bool Matrix::isDiagonal() const {
    if (!isSquare()) return false;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (j == i) continue;
            if (!equalsZero(data[i][j])) return false;
        }
    }
    return true;
}

// 列满秩矩阵
bool Matrix::isFullRank() const {
    if (isEmpty()) return false;
    return rank() == cols;
}

// 正交矩阵：A * A^T = I
bool Matrix::isOrthogonal() const {
    if (!isSquare()) return false;
    Matrix multi{ *this * transpose() };
    Matrix identi{ identity(rows) };
    return multi == identi;
}

// 正定矩阵：顺序主子式均>0
bool Matrix::isPositiveDefinite() const {
    if (!isSymmetric()) return false;
    // 遍历顺序主子式（从自身行列式开始）
    Matrix sub{ *this };
    for (int n = rows - 1; n >= 0; n--) {
        double d = sub.determinant();
        if (d < 0.0 || equalsZero(d)) return false;
        // 收缩
        sub = sub.getSubMatrix(n, n);
    }
    return true;
}

// 上三角矩阵
bool Matrix::isUpperTriangular() const {
    if (!isSquare()) return false;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < i; j++) {
            if (!equalsZero(data[i][j])) return false;
        }
    }
    return true;
}

// 行阶梯型矩阵
bool Matrix::isEchelonForm() const {
    if (isEmpty()) return false;
    // 上一行首个非零元素所在列
    int index = -1;
    // 判断每行是否总满足new_index > index
    for (int i = 0; i < rows; i++) {
        bool isZeroRow = true;
        for (int j = 0; j < cols; j++) {
            // 首个非零元素
            if (!equalsZero(data[i][j])) {
                if (j <= index) return false;
                index = j;
                isZeroRow = false;
                break;
            }
        }
        if (isZeroRow) index = cols;
    }
    return true;
}

// 简化阶梯型矩阵
bool Matrix::isReducedEchelonForm() const {
    // 必须为阶梯型
    if (!isEchelonForm()) return false;
    // 上一行首个非零元素所在列
    int startCol = 0;
    // 行遍历
    for (int i = 0; i < rows; i++) {
        bool isZeroRow = true;
        for (int j = startCol; j < cols; j++) {
            // 首个非零元素
            if (!equalsZero(data[i][j])) {
                // 是否为1
                if (!equalsZero(data[i][j] - 1.0)) return false;
                // 该列其他元素是否为0
                for (int k = 0; k < i; k++) {
                    if (!equalsZero(data[k][j])) return false;
                }
                startCol = j + 1;
                isZeroRow = false;
                break;
            }
        }
        if (isZeroRow) break;
    }
    return true;
}
```

### 六、基本输入与输出

#### 1.输入输出运算符重载(友元)

```cpp
std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    for (int i = 0; i < matrix.rows; i++) {
        os << "[ ";
        for (int j = 0; j < matrix.cols; j++) {
            if (equalsZero(matrix.data[i][j])) os << 0.0; // 防止输出-0
            else os << matrix.data[i][j];
            if (j < matrix.cols - 1) os << ", ";
        }
        os << " ]" << std::endl;
    }
    return os;
}

std::istream& operator>>(std::istream& is, Matrix& matrix) {
    int rows, cols;
    is >> rows >> cols;
    matrix = Matrix{ rows, cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            is >> matrix.data[i][j];
        }
    }
    return is;
}
```

#### 2.标准控制台输出函数

```cpp
void Matrix::print() const {
    std::cout << (*this) << std::endl;
}
```

### 七、使用示例

下面是一个简单的使用示例：

```cpp
#include "Matrix.h"
#include <iostream>

int main() {
    // 创建一个3x3矩阵
    std::vector<std::vector<double>> values = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    Matrix A{ values };
    
    std::cout << "矩阵A:" << std::endl;
    A.print();
    
    // 计算行列式
    std::cout << "det(A) = " << A.determinant() << std::endl;
    
    // 计算转置
    Matrix AT = A.transpose();
    std::cout << "A的转置:" << std::endl;
    AT.print();
    
    // 解线性方程组示例
    Matrix B{ 3, 1 };
    B(0, 0) = 1;
    B(1, 0) = 2;
    B(2, 0) = 3;
    
    std::cout << "解方程组Ax=b，其中b=" << std::endl;
    B.print();
    
    Matrix x{ A.solve(B) };
    std::cout << "解x=" << std::endl;
    x.print();
    
    return 0;
}
```

### 八、设计思考与总结

在实现这个矩阵库时，我做了以下几个关键设计决策：

1. **使用`std::vector`而不是原生数组**：虽然原生数组性能可能稍好，但`std::vector`提供了更好的内存管理和安全性，特别是在处理动态大小时。

2. **异常安全设计**：所有可能出错的操作都抛出了适当的异常，帮助用户快速定位问题。

3. **浮点数精度处理**：通过`equalsZero`函数统一处理浮点数比较，避免了因精度问题导致的错误。

4. **算法选择**：
   - 行列式计算使用高斯消元法，时间复杂度为O(n³)
   - 矩阵求逆使用初等变换法，稳定可靠
   - 解方程组使用行阶梯形法，可以处理无解、唯一解和无穷多解的情况

这个矩阵库实现了线性代数中的核心概念，可以作为学习C++和线性代数的实践项目，也可以作为小型科学计算项目的基础组件。未来可以考虑添加更多高级功能，如特征值计算、矩阵对角化等。

### 九、源码

[GitHub源码](https://github.com/SiriLee/Matrix "矩阵类源码")

#### ` Matrix.h `

```cpp
#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>
#include <set>

class Matrix {
private:
    std::vector<std::vector<double>> data;
    int rows;
    int cols;

    //私有辅助方法
    void avoidEmpty() const; //矩阵为空时抛出错误
    void swapRows(int row1, int row2);
    void scaleRow(int row, double scalar);
    void addScaledRow(int targetRow, int sourceRow, double scalar);
    Matrix getSolutionVector(int len, const std::set<int>& leadingUnknowns) const; //特解向量
    Matrix getSolutionVector(int index, int len, const std::set<int>& leadingUnknowns) const; //基础解系向量
public:
    //构造函数和析构函数
    Matrix();
    Matrix(int rows, int cols);
    Matrix(int rows, int cols, double initValue);
    Matrix(const std::vector<std::vector<double>>& values);
    Matrix(const Matrix& other);
    Matrix(Matrix&& other) noexcept;
    ~Matrix() = default;

    //矩阵操作
    Matrix getSubMatrix(int excludedRow, int excludedCol) const;
    Matrix getSubMatrix(int startRow, int endRow, int startCol, int endCol) const;
    Matrix combine(const Matrix&) const; //行数相同两矩阵合并

    //基本访问器
    int getRows() const;
    int getCols() const;
    double& operator()(int row, int col);
    const double& operator()(int row, int col) const;
    operator std::vector<std::vector<double>>() const; // 类型转换

    //赋值和算数运算
    Matrix& operator=(const Matrix& other);
    Matrix& operator=(Matrix&& other) noexcept;
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator*(double scalar) const;

    //复合赋值运算
    Matrix& operator+=(const Matrix& other);
    Matrix& operator-=(const Matrix& other);
    Matrix& operator*=(const Matrix& other);
    Matrix& operator*=(double scalar);

    //比较运算
    bool operator==(const Matrix& other) const;
    bool operator!=(const Matrix& other) const;

    //特殊矩阵
    static Matrix identity(int size);
    static Matrix zeros(int rows, int cols);
    static Matrix ones(int rows, int cols);

    //矩阵运算
    double determinant() const;      //行列式
    Matrix adjugate() const;         //伴随矩阵
    Matrix inverse() const;          //逆矩阵
    Matrix transpose() const;        //转置
    int rank() const;                //秩
    Matrix pow(int exponent) const;  //方阵幂次
    double dotProduct(const Matrix&) const; //内积
    double trace() const;            //迹

    //矩阵变换
    Matrix echelonForm() const;      //阶梯形
    Matrix reducedEchelonForm() const; //简化阶梯形
    
    //求解方程组
    Matrix solve() const;            //齐次
    Matrix solve(const Matrix&) const; //非齐次

    //输入输出
    friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix);
    friend std::istream& operator>>(std::istream& is, Matrix& matrix);  //行、列、数据

    //矩阵属性
    bool isEmpty() const;
    bool isSquare() const;
    bool isVector() const;    //列向量
    bool isZeroMatrix() const;       //零矩阵
    bool isSingular() const;         //奇异
    bool isSymmetric() const;        //对称
    bool isDiagonal() const;         //对角
    bool isFullRank() const;         //列满秩
    bool isOrthogonal() const;       //正交
    bool isPositiveDefinite() const; //正定
    bool isUpperTriangular() const;  //上三角
    bool isEchelonForm() const;      //阶梯型
    bool isReducedEchelonForm() const; //简化阶梯型

    //工具函数
    Matrix getRowVector(int row) const;
    Matrix getColVector(int col) const;
    void print() const;
};
//非成员函数
Matrix operator*(double scalar, const Matrix& matrix);
bool equalsZero(double num, double epsilon = 1e-10); //浮点数等于0

#endif
```

#### ` Matrix.cpp `

```cpp
#include "Matrix.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>

//构造函数
Matrix::Matrix() : rows{ 0 }, cols{ 0 } {}

Matrix::Matrix(int rows, int cols) : Matrix{ rows, cols, 0.0 } {}

Matrix::Matrix(int rows, int cols, double initValue) : rows{ rows }, cols{ cols } {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument{ "Matrix dimensions must be positive" };
    }
    data.resize(rows, std::vector<double>(cols, initValue));
}

Matrix::Matrix(const std::vector<std::vector<double>>& values) {
    if (values.empty() || values[0].empty()) {
        rows = 0; cols = 0; return;
    }
    rows = static_cast<int>(values.size());
    cols = static_cast<int>(values[0].size());
    for (int i = 1; i < rows; i++) {
        if (static_cast<int>(values[i].size()) != cols) {
            throw std::invalid_argument{ "All rows must have the same number of columns in a matrix" };
        }
    }
    data = values;
}

Matrix::Matrix(const Matrix& other) : rows{ other.rows }, cols{ other.cols }, data{ other.data } {}

Matrix::Matrix(Matrix&& other) noexcept : rows{ other.rows }, cols{ other.cols }, data{ std::move(other.data) } {}

//私有辅助方法
inline void Matrix::avoidEmpty() const {
    if (isEmpty()) {
        throw std::domain_error{ "The matrix is empty" };
    }
}

void Matrix::swapRows(int row1, int row2) {
    if (row1 < 0 || row1 >= rows || row2 < 0 || row2 >= rows) {
        throw std::out_of_range{ "Row index out of range" };
    }
    if (row1 == row2) return;
    std::swap(data[row1], data[row2]);
}

void Matrix::scaleRow(int row, double scalar) {
    if (row < 0 || row >= rows) {
        throw std::out_of_range{ "Row index out of range" };
    }
    for (int j = 0; j < cols; j++) {
        data[row][j] *= scalar;
    }
}

void Matrix::addScaledRow(int targetRow, int sourceRow, double scalar) {
    if (targetRow < 0 || targetRow >= rows || sourceRow < 0 || sourceRow >= rows) {
        throw std::out_of_range{ "Row index out of range" };
    }
    for (int j = 0; j < cols; j++) {
        data[targetRow][j] += data[sourceRow][j] * scalar;
    }
}

//特解向量
Matrix Matrix::getSolutionVector(int len, const std::set<int>& leadingUnknowns) const {
    if (!isVector()) {
        throw std::domain_error{ "The matrix must be a vector" };
    }
    Matrix result{ len, 1 };
    int row = 0;
    for (int i = 0; i < len; i++) {
        if (leadingUnknowns.find(i) != leadingUnknowns.end()) {
            if (row >= rows) {
                throw std::invalid_argument{ "The set of leading unknowns is unreasonable" };
            }
            result(i, 0) = data[row][0];
            row++;
            continue;
        }
        result(i, 0) = 0.0;
    }
    return result;
}

//解系向量
Matrix Matrix::getSolutionVector(int index, int len, const std::set<int>& leadingUnknowns) const {
    if (!isVector()) {
        throw std::domain_error{ "The matrix must be a vector" };
    }
    if (index < 0 || index >= len) {
        throw std::invalid_argument{ "The index of unknown is out of range" };
    }
    Matrix result{ len, 1 };
    int row = 0;
    for (int i = 0; i < len; i++) {
        if (leadingUnknowns.find(i) != leadingUnknowns.end()) {
            if (row >= rows || i == index) {
                throw std::invalid_argument{ "The set of leading unknowns is unreasonable" };
            }
            result(i, 0) = -data[row][0];
            row++;
            continue;
        }
        if (i == index) result(i, 0) = 1.0;
        else result(i, 0) = 0.0;
    }
    return result;
}

//矩阵操作
Matrix Matrix::getSubMatrix(int excludedRow, int excludedCol) const {
    if (excludedRow < 0 || excludedRow >= rows ||
        excludedCol < 0 || excludedCol >= cols) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    if (rows == 1 && cols == 1) return Matrix{};
    Matrix sub{ rows - 1, cols - 1 };
    int subRow = 0;
    for (int i = 0; i < rows; i++) {
        if (i == excludedRow) continue;
        int subCol = 0;
        for (int j = 0; j < cols; j++) {
            if (j == excludedCol) continue;
            sub(subRow, subCol) = data[i][j];
            subCol++;
        }
        subRow++;
    }
    return sub;
}

Matrix Matrix::getSubMatrix(int startRow, int endRow, int startCol, int endCol) const {
    if (startRow < 0 || endRow >= rows || startRow > endRow ||
        startCol < 0 || endCol >= cols || startCol > endCol) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    Matrix sub{ endRow - startRow + 1, endCol - startCol + 1 };
    int subRow = 0;
    for (int i = startRow; i <= endRow; i++) {
        int subCol = 0;
        for (int j = startCol; j <= endCol; j++) {
            sub(subRow, subCol) = data[i][j];
            subCol++;
        }
        subRow++;
    }
    return sub;
}

Matrix Matrix::combine(const Matrix& other) const {
    if (isEmpty()) return other;
    if (rows != other.rows) {
        throw std::invalid_argument{ "The rows of matrices need to be identical" };
    }
    Matrix result{ rows, cols + other.cols };
    for (int i = 0; i < rows; i++) {
        int j = 0;
        for (int k = 0; k < cols; k++) {
            result(i, j++) = data[i][k];
        }
        for (int k = 0; k < other.cols; k++) {
            result(i, j++) = other.data[i][k];
        }
    }
    return result;
}

//基本访问器
inline int Matrix::getRows() const { return rows; }

inline int Matrix::getCols() const { return cols; }

double& Matrix::operator()(int row, int col) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    return data[row][col];
}

const double& Matrix::operator()(int row, int col) const {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    return data[row][col];
}

inline Matrix::operator std::vector<std::vector<double>>() const {
    return data;
}

//赋值和算数运算
Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        data = other.data;
    }
    return *this;
}

Matrix& Matrix::operator=(Matrix&& other) noexcept {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        data = std::move(other.data);
    }
    return *this;
}

Matrix Matrix::operator+(const Matrix& other) const {
    avoidEmpty();
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument{ "Matrix dimensions must match for addition" };
    }
    Matrix result{ rows, cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result(i, j) = data[i][j] + other.data[i][j];
        }
    }
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    avoidEmpty();
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument{ "Matrix dimensions must match for subtraction" };
    }
    Matrix result{ rows, cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result(i, j) = data[i][j] - other.data[i][j];
        }
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    avoidEmpty();
    if (cols != other.rows) {
        throw std::invalid_argument{ "Matrix dimensions must match for multiplication" };
    }
    Matrix result{ rows, other.cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < cols; k++) {
                sum += data[i][k] * other.data[k][j];
            }
            result(i, j) = sum;
        }
    }
    return result;
}

Matrix Matrix::operator*(double scalar) const {
    avoidEmpty();
    Matrix result{ rows, cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result(i, j) = data[i][j] * scalar;
        }
    }
    return result;
}

Matrix operator*(double scalar, const Matrix& matrix) {
    return matrix * scalar;
}

//复合赋值运算
Matrix& Matrix::operator+=(const Matrix& other) {
    *this = *this + other;
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
    *this = *this - other;
    return *this;
}

Matrix& Matrix::operator*=(const Matrix& other) {
    *this = *this * other;
    return *this;
}

Matrix& Matrix::operator*=(double scalar) {
    *this = *this * scalar;
    return *this;
}

// 比较运算
bool Matrix::operator==(const Matrix& other) const {
    avoidEmpty();
    if (rows != other.rows || cols != other.cols) {
        return false;
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (!equalsZero(data[i][j] - other.data[i][j])) {
                return false;
            }
        }
    }
    return true;
}

bool Matrix::operator!=(const Matrix& other) const {
    return !(*this == other);
}

//特殊矩阵
Matrix Matrix::identity(int size) {
    if (size <= 0) {
        throw std::invalid_argument{ "Invalid size for matrix" };
    }
    Matrix result{ size, size, 0.0 };
    for (int i = 0; i < size; i++) {
        result(i, i) = 1.0;
    }
    return result;
}

Matrix Matrix::zeros(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument{ "Invalid size for matrix" };
    }
    Matrix result{ rows, cols, 0.0 };
    return result;
}

Matrix Matrix::ones(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument{ "Invalid size for matrix" };
    }
    Matrix result{ rows, cols, 1.0 };
    return result;
}

//行列式
double Matrix::determinant() const {
    if (!isSquare()) {
        throw std::domain_error{ "Determinant is only defined for square matrices" };
    }
    int sign = 1;
    Matrix upperTri{ *this };
    int topRow = 0;
    for (int j = 0; j < cols && topRow < rows; j++) {
        int pivotRow = -1;
        for (int i = topRow; i < rows; i++) {
            if (!equalsZero(upperTri(i, j))) {
                pivotRow = i;
                break;
            }
        }
        if (pivotRow == -1) continue;
        if (pivotRow != topRow) {
            upperTri.swapRows(topRow, pivotRow);
            sign = -sign;
        }
        for (int i = topRow + 1; i < rows; i++) {
            if (equalsZero(upperTri(i, j))) continue;
            double scalar = -upperTri(i, j) / upperTri(topRow, j);
            upperTri.addScaledRow(i, topRow, scalar);
        }
        topRow++;
    }
    double result = sign;
    for (int i = 0; i < rows; i++) {
        result *= upperTri.data[i][i];
    }
    return result;
}

//伴随矩阵
Matrix Matrix::adjugate() const {
    if (!isSquare()) {
        throw std::domain_error{ "Adjugate is only defined for square matrices" };
    }
    Matrix result{ rows, cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Matrix sub{ getSubMatrix(i, j) };
            double algeCofactor = ((i + j) % 2 ? -1.0 : 1.0) * sub.determinant();
            result(j, i) = algeCofactor;
        }
    }
    return result;
}

//逆矩阵
Matrix Matrix::inverse() const {
    if (!isSquare()) {
        throw std::domain_error{ "Inverse is only defined for square matrices" };
    }
    Matrix identityMatrix{ identity(rows) };
    Matrix augmented{ combine(identityMatrix) };
    Matrix reduced{ augmented.reducedEchelonForm() };
    Matrix leftPart{ reduced.getSubMatrix(0, rows - 1, 0, cols - 1) };
    if (leftPart != identityMatrix) {
        throw std::domain_error{ "Matrix is singular and cannot be inverted" };
    }
    return reduced.getSubMatrix(0, rows - 1, cols, reduced.cols - 1);
}

//转置
Matrix Matrix::transpose() const {
    avoidEmpty();
    Matrix result{ cols, rows };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) 
            result(j, i) = data[i][j];
    }
    return result;
}

//秩
int Matrix::rank() const {
    avoidEmpty();
    Matrix echelon{ echelonForm() };
    int r = 0;
    for (int i = 0; i < rows; i++) {
        bool isZeroRow = true;
        for (int j = 0; j < cols; j++) {
            if (!equalsZero(echelon(i, j))) {
                isZeroRow = false;
                break;
            }
        }
        if (isZeroRow) break;
        r++;
    }
    return r;
}

//方阵幂次
Matrix Matrix::pow(int exponent) const {
    if (!isSquare()) {
        throw std::domain_error{ "Power is only defined for square matrices" };
    }
    if (exponent == 0) return identity(rows);
    Matrix base{};
    if (exponent < 0) {
        base = inverse();
        exponent = -exponent;
    } else base = *this;
    Matrix result{ identity(rows) };
    while (exponent) {
        if (exponent & 1) result *= base;
        exponent >>= 1;
        base *= base;
    }
    return result;
}

//内积
double Matrix::dotProduct(const Matrix& other) const {
    if (!isVector() || !other.isVector() || rows != other.rows) {
        throw std::invalid_argument{ "Matrices must be column vectors of the same length" };
    }
    double result = 0.0;
    for (int i = 0; i < rows; i++) {
        result += data[i][0] * other.data[i][0];
    }
    return result;
}

//迹
double Matrix::trace() const {
    if (!isSquare()) {
        throw std::domain_error{ "Trace is only defined for square matrices" };
    }
    double result = 0.0;
    for (int i = 0; i < rows; i++) {
        result += data[i][i];
    }
    return result;
}

//行阶梯型
Matrix Matrix::echelonForm() const {
    avoidEmpty();
    if (isEchelonForm()) return *this;
    Matrix result{ *this };
    int topRow = 0;
    for (int j = 0; j < cols && topRow < rows; j++) {
        int pivotRow = -1;
        for (int i = topRow; i < rows; i++) {
            if (!equalsZero(result(i, j))) {
                pivotRow = i;
                break;
            }
        }
        if (pivotRow == -1) continue;
        if (pivotRow != topRow) result.swapRows(topRow, pivotRow);
        for (int i = topRow + 1; i < rows; i++) {
            if (equalsZero(result(i, j))) continue;
            double scalar = -result(i, j) / result(topRow, j);
            result.addScaledRow(i, topRow, scalar);
        }
        topRow++;
    }
    return result;
}

//简化行阶梯形
Matrix Matrix::reducedEchelonForm() const {
    avoidEmpty();
    if (isReducedEchelonForm()) return *this;
    Matrix result{ echelonForm() };
    for (int i = rows - 1; i >= 0; i--) {
        int pivotCol = -1;
        for (int j = 0; j < cols; j++) {
            if (!equalsZero(result(i, j))) {
                pivotCol = j;
                break;
            }
        }
        if (pivotCol == -1) continue;
        double pivotValue = result(i, pivotCol);
        if (!equalsZero(pivotValue - 1.0)) {
            result.scaleRow(i, 1.0 / pivotValue);
            result(i, pivotCol) = 1.0;
        }
        for (int r = 0; r < rows; r++) {
            double factor = result(r, pivotCol);
            if (r == i || equalsZero(factor)) continue;
            result.addScaledRow(r, i, -factor);
            if (equalsZero(result(r, pivotCol))) {
                result(r, pivotCol) = 0.0;
            }
        }
    }
    return result;
}

//齐次线性方程组
Matrix Matrix::solve() const {
    avoidEmpty();
    Matrix result{ solve(Matrix{ rows, 1, 0.0 }) };
    if (result.cols <= 1) return result;
    return result.getSubMatrix(0, result.rows - 1, 1, result.cols - 1);
}

//非齐次线性方程组
Matrix Matrix::solve(const Matrix& other) const {
    avoidEmpty();
    if (!other.isVector() || rows != other.rows) {
        throw std::invalid_argument{ "The argument matrix must be a vector with the same rows" };
    }
    Matrix augmentedReduced{ combine(other).reducedEchelonForm() }; //增广的简化阶梯型
    int r = augmentedReduced.rank();
    Matrix reducedEchelon{ augmentedReduced.getSubMatrix(0, rows - 1, 0, cols - 1) };
    if (reducedEchelon.rank() < r) return Matrix{}; //无解
    Matrix b{ augmentedReduced.getColVector(cols) };
    if (r == cols) return b; //唯一解
    std::set<int> leadingUnknowns{}; //非自由未知量所在列集合
    int colIndex = -1;
    for (int i = 0; i < rows; i++) {
        bool isZeroRow = true;
        for (int j = colIndex + 1; j < cols; j++) {
            if (!equalsZero(reducedEchelon(i, j))) {
                leadingUnknowns.insert(colIndex = j);
                isZeroRow = false;
                break;
            }
        }
        if (isZeroRow) break;
    }
    Matrix result{ b.getSolutionVector(cols, leadingUnknowns) }; //特解
    for (int j = 0; j < cols; j++) {
        if (leadingUnknowns.find(j) != leadingUnknowns.end()) continue;
        Matrix colVector{ reducedEchelon.getColVector(j) };
        Matrix solutionVector{ colVector.getSolutionVector(j, cols, leadingUnknowns) };
        result = result.combine(solutionVector); //基础解系
    }
    return result;
}

//输入输出
std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    for (int i = 0; i < matrix.rows; i++) {
        os << "[ ";
        for (int j = 0; j < matrix.cols; j++) {
            if (equalsZero(matrix.data[i][j])) os << 0.0;
            else os << matrix.data[i][j];
            if (j < matrix.cols - 1) os << ", ";
        }
        os << " ]" << std::endl;
    }
    return os;
}

std::istream& operator>>(std::istream& is, Matrix& matrix) {
    int rows, cols;
    is >> rows >> cols;
    matrix = Matrix{ rows, cols };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            is >> matrix.data[i][j];
        }
    }
    return is;
}

//类型判断
inline bool Matrix::isEmpty() const {
    return rows == 0 || cols == 0;
}

inline bool Matrix::isSquare() const {
    return !isEmpty() && rows == cols;
}

//列向量
inline bool Matrix::isVector() const {
    return cols == 1;
}

//零矩阵
bool Matrix::isZeroMatrix() const {
    if (isEmpty()) return false;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (!equalsZero(data[i][j])) return false;
        }
    }
    return true;
}

//奇异
bool Matrix::isSingular() const {
    if (!isSquare()) return false;
    return equalsZero(determinant());
}

//对称
bool Matrix::isSymmetric() const {
    if (!isSquare()) return false;
    for (int i = 0; i < rows; i++) {
        for (int j = i + 1; j < cols; j++) {
            if (!equalsZero(data[i][j] - data[j][i])) {
                return false;
            }
        }
    }
    return true;
}

//对角
bool Matrix::isDiagonal() const {
    if (!isSquare()) return false;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (j == i) continue;
            if (!equalsZero(data[i][j])) return false;
        }
    }
    return true;
}

//列满秩
bool Matrix::isFullRank() const {
    if (isEmpty()) return false;
    return rank() == cols;
}

//正交
bool Matrix::isOrthogonal() const {
    if (!isSquare()) return false;
    Matrix multi{ *this * transpose() };
    Matrix identi{ identity(rows) };
    return multi == identi;
}

//正定
bool Matrix::isPositiveDefinite() const {
    if (!isSymmetric()) return false;
    Matrix sub{ *this };
    for (int n = rows - 1; n >= 0; n--) {
        double d = sub.determinant();
        if (d < 0.0 || equalsZero(d)) return false;
        sub = sub.getSubMatrix(n, n);
    }
    return true;
}

//上三角
bool Matrix::isUpperTriangular() const {
    if (!isSquare()) return false;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < i; j++) {
            if (!equalsZero(data[i][j])) return false;
        }
    }
    return true;
}

//阶梯型
bool Matrix::isEchelonForm() const {
    if (isEmpty()) return false;
    int index = -1;
    for (int i = 0; i < rows; i++) {
        bool isZeroRow = true;
        for (int j = 0; j < cols; j++) {
            if (!equalsZero(data[i][j])) {
                if (j <= index) return false;
                index = j;
                isZeroRow = false;
                break;
            }
        }
        if (isZeroRow) index = cols;
    }
    return true;
}

//简化阶梯型
bool Matrix::isReducedEchelonForm() const {
    if (!isEchelonForm()) return false;
    int startCol = 0;
    for (int i = 0; i < rows; i++) {
        bool isZeroRow = true;
        for (int j = startCol; j < cols; j++) {
            if (!equalsZero(data[i][j])) {
                if (!equalsZero(data[i][j] - 1.0)) return false;
                for (int k = 0; k < i; k++) {
                    if (!equalsZero(data[k][j])) return false;
                }
                startCol = j + 1;
                isZeroRow = false;
                break;
            }
        }
        if (isZeroRow) break;
    }
    return true;
}

//工具函数
Matrix Matrix::getRowVector(int row) const {
    if (row < 0 || row >= rows) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    Matrix result{ 1, cols };
    for (int i = 0; i < cols; i++) {
        result(0, i) = data[row][i];
    }
    return result;
}

Matrix Matrix::getColVector(int col) const {
    if (col < 0 || col >= cols) {
        throw std::out_of_range{ "Matrix index out of range" };
    }
    Matrix result{ rows, 1 };
    for (int i = 0; i < rows; i++) {
        result(i, 0) = data[i][col];
    }
    return result;
}

void Matrix::print() const {
    std::cout << (*this) << std::endl;
}

inline bool equalsZero(double num, double epsilon) {
    return std::abs(num) < epsilon;
}
```

#### ` test.cpp `

```cpp
#include "Matrix.h"
#include <iomanip>
#include <limits>

Matrix matrixA{};
Matrix matrixB{};

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printMenu() {
    std::cout << "\n=== 矩阵类测试菜单 ===\n";
    std::cout << "0. 退出程序\n";
    std::cout << "1. 创建新矩阵\n";
    std::cout << "2. 打印当前矩阵\n";
    std::cout << "3. 矩阵加法 (A + B)\n";
    std::cout << "4. 矩阵减法 (A - B)\n";
    std::cout << "5. 矩阵乘法 (A * B)\n";
    std::cout << "6. 矩阵数乘 (A * scalar)\n";
    std::cout << "7. 矩阵转置\n";
    std::cout << "8. 计算行列式\n";
    std::cout << "9. 计算逆矩阵\n";
    std::cout << "10. 计算秩\n";
    std::cout << "11. 计算迹\n";
    std::cout << "12. 计算矩阵幂\n";
    std::cout << "13. 获取阶梯形\n";
    std::cout << "14. 获取简化阶梯形\n";
    std::cout << "15. 求解齐次方程组\n";
    std::cout << "16. 求解非齐次方程组\n";
    std::cout << "17. 获取子矩阵\n";
    std::cout << "18. 合并矩阵\n";
    std::cout << "19. 内积运算\n";
    std::cout << "20. 测试矩阵属性\n";
    std::cout << "21. 创建特殊矩阵\n";
    std::cout << "========================\n";
    std::cout << "当前矩阵A: " << (matrixA.isEmpty() ? "空" : "已定义") << std::endl;
    std::cout << "当前矩阵B: " << (matrixB.isEmpty() ? "空" : "已定义") << std::endl;
    std::cout << "请选择操作 (0-21): ";
}

Matrix createMatrix() {
    int choice{};
    std::cout << "\n创建矩阵方式:\n";
    std::cout << "1. 指定行列并输入元素\n";
    std::cout << "2. 指定行列和初始值\n";
    std::cout << "3. 从二维向量创建\n";
    std::cout << "请选择: ";
    std::cin >> choice;

    if (choice == 1) {
        std::cout << "输入行数、列数和矩阵内容: ";
        Matrix m{};
        std::cin >> m;
        return m;
    }
    else if (choice == 2) {
        int rows{}, cols{};
        double initVal{};
        std::cout << "输入行数: ";
        std::cin >> rows;
        std::cout << "输入列数: ";
        std::cin >> cols;
        std::cout << "输入初始值: ";
        std::cin >> initVal;
        return Matrix{ rows, cols, initVal };
    }
    else if (choice == 3) {
        int rows{}, cols{};
        std::cout << "输入行数: ";
        std::cin >> rows;
        std::cout << "输入列数: ";
        std::cin >> cols;
        std::vector<std::vector<double>> data{ static_cast<size_t>(rows),
                                              std::vector<double>(static_cast<size_t>(cols)) };
        std::cout << "输入" << rows << "x" << cols << "矩阵元素:\n";
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                std::cin >> data[i][j];
            }
        }
        return Matrix{ data };
    }
    return Matrix{};
}

void testMatrixProperties(Matrix& m) {
    if (m.isEmpty()) {
        std::cout << "矩阵为空\n";
        return;
    }

    std::cout << "\n矩阵属性测试:\n";
    std::cout << "1. 是否为方阵: " << (m.isSquare() ? "是" : "否") << std::endl;
    std::cout << "2. 是否为向量: " << (m.isVector() ? "是" : "否") << std::endl;
    std::cout << "3. 是否为零矩阵: " << (m.isZeroMatrix() ? "是" : "否") << std::endl;
    std::cout << "4. 是否为奇异矩阵: " << (m.isSingular() ? "是" : "否") << std::endl;
    std::cout << "5. 是否为对称矩阵: " << (m.isSymmetric() ? "是" : "否") << std::endl;
    std::cout << "6. 是否为对角矩阵: " << (m.isDiagonal() ? "是" : "否") << std::endl;
    std::cout << "7. 是否为列满秩: " << (m.isFullRank() ? "是" : "否") << std::endl;
    std::cout << "8. 是否为正交矩阵: " << (m.isOrthogonal() ? "是" : "否") << std::endl;
    std::cout << "9. 是否为正定矩阵: " << (m.isPositiveDefinite() ? "是" : "否") << std::endl;
    std::cout << "10. 是否为上三角矩阵: " << (m.isUpperTriangular() ? "是" : "否") << std::endl;
    std::cout << "11. 是否为阶梯形: " << (m.isEchelonForm() ? "是" : "否") << std::endl;
    std::cout << "12. 是否为简化阶梯形: " << (m.isReducedEchelonForm() ? "是" : "否") << std::endl;
}

int main() {
    int choice{};

    std::cout << "矩阵类测试程序\n";
    std::cout << "注意: 本程序调用矩阵类的方法，异常由类内部处理\n";

    do {
        printMenu();
        std::cin >> choice;
        clearInput();

        try {
            switch (choice) {
            case 0:
                std::cout << "退出程序\n";
                break;

            case 1: {
                std::cout << "选择要创建的矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                if (mChoice == 1) {
                    matrixA = createMatrix();
                }
                else {
                    matrixB = createMatrix();
                }
                clearInput();
                break;
            }

            case 2:
                std::cout << "\n矩阵A:\n";
                matrixA.print();
                std::cout << "\n矩阵B:\n";
                matrixB.print();
                break;

            case 3: {
                Matrix result = matrixA + matrixB;
                std::cout << "A + B =\n";
                result.print();
                break;
            }

            case 4: {
                Matrix result = matrixA - matrixB;
                std::cout << "A - B =\n";
                result.print();
                break;
            }

            case 5: {
                Matrix result = matrixA * matrixB;
                std::cout << "A * B =\n";
                result.print();
                break;
            }

            case 6: {
                double scalar{};
                std::cout << "输入标量值: ";
                std::cin >> scalar;
                Matrix result = matrixA * scalar;
                std::cout << "A * " << scalar << " =\n";
                result.print();
                clearInput();
                break;
            }

            case 7: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                Matrix result = (mChoice == 1) ? matrixA.transpose() : matrixB.transpose();
                std::cout << "转置结果:\n";
                result.print();
                clearInput();
                break;
            }

            case 8: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                double det = (mChoice == 1) ? matrixA.determinant() : matrixB.determinant();
                std::cout << "行列式值: " << det << std::endl;
                clearInput();
                break;
            }

            case 9: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                Matrix result = (mChoice == 1) ? matrixA.inverse() : matrixB.inverse();
                std::cout << "逆矩阵:\n";
                result.print();
                clearInput();
                break;
            }

            case 10: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                int r = (mChoice == 1) ? matrixA.rank() : matrixB.rank();
                std::cout << "矩阵的秩: " << r << std::endl;
                clearInput();
                break;
            }

            case 11: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                double tr = (mChoice == 1) ? matrixA.trace() : matrixB.trace();
                std::cout << "矩阵的迹: " << tr << std::endl;
                clearInput();
                break;
            }

            case 12: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                int exponent{};
                std::cout << "输入指数: ";
                std::cin >> exponent;
                Matrix result = (mChoice == 1) ? matrixA.pow(exponent) : matrixB.pow(exponent);
                std::cout << "矩阵的" << exponent << "次幂:\n";
                result.print();
                clearInput();
                break;
            }

            case 13: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                Matrix result = (mChoice == 1) ? matrixA.echelonForm() : matrixB.echelonForm();
                std::cout << "阶梯形:\n";
                result.print();
                clearInput();
                break;
            }

            case 14: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                Matrix result = (mChoice == 1) ? matrixA.reducedEchelonForm() : matrixB.reducedEchelonForm();
                std::cout << "简化阶梯形:\n";
                result.print();
                clearInput();
                break;
            }

            case 15: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                Matrix result = (mChoice == 1) ? matrixA.solve() : matrixB.solve();
                std::cout << "齐次方程组的解:\n";
                result.print();
                clearInput();
                break;
            }

            case 16: {
                std::cout << "选择系数矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                Matrix coef = (mChoice == 1) ? matrixA : matrixB;

                std::cout << "创建常数项矩阵:\n";
                Matrix constant = createMatrix();

                Matrix result = coef.solve(constant);
                std::cout << "非齐次方程组的解:\n";
                result.print();
                clearInput();
                break;
            }

            case 17: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                Matrix& m = (mChoice == 1) ? matrixA : matrixB;

                int type{};
                std::cout << "子矩阵类型 (1-指定行列排除, 2-指定范围): ";
                std::cin >> type;

                if (type == 1) {
                    int exRow{}, exCol{};
                    std::cout << "输入要排除的行和列（0开始）: ";
                    std::cin >> exRow >> exCol;
                    Matrix result = m.getSubMatrix(exRow, exCol);
                    std::cout << "子矩阵:\n";
                    result.print();
                }
                else {
                    int startRow{}, endRow{}, startCol{}, endCol{};
                    std::cout << "输入起始行、结束行、起始列、结束列（0开始）: ";
                    std::cin >> startRow >> endRow >> startCol >> endCol;
                    Matrix result = m.getSubMatrix(startRow, endRow, startCol, endCol);
                    std::cout << "子矩阵:\n";
                    result.print();
                }
                clearInput();
                break;
            }

            case 18: {
                Matrix result = matrixA.combine(matrixB);
                std::cout << "合并结果:\n";
                result.print();
                break;
            }

            case 19: {
                double dot = matrixA.dotProduct(matrixB);
                std::cout << "A和B的内积: " << dot << std::endl;
                break;
            }

            case 20: {
                std::cout << "选择矩阵 (1-A, 2-B): ";
                int mChoice{};
                std::cin >> mChoice;
                Matrix& m = (mChoice == 1) ? matrixA : matrixB;
                testMatrixProperties(m);
                clearInput();
                break;
            }

            case 21: {
                std::cout << "特殊矩阵类型:\n";
                std::cout << "1. 单位矩阵\n";
                std::cout << "2. 零矩阵\n";
                std::cout << "3. 全1矩阵\n";
                std::cout << "请选择: ";
                int type{};
                std::cin >> type;

                int rows{}, cols{};
                std::cout << "输入行数: ";
                std::cin >> rows;

                if (type == 1) {
                    Matrix m = Matrix::identity(rows);
                    std::cout << "单位矩阵:\n";
                    m.print();
                }
                else if (type == 2) {
                    std::cout << "输入列数: ";
                    std::cin >> cols;
                    Matrix m = Matrix::zeros(rows, cols);
                    std::cout << "零矩阵:\n";
                    m.print();
                }
                else if (type == 3) {
                    std::cout << "输入列数: ";
                    std::cin >> cols;
                    Matrix m = Matrix::ones(rows, cols);
                    std::cout << "全1矩阵:\n";
                    m.print();
                }
                clearInput();
                break;
            }

            default:
                std::cout << "无效选择，请重试\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "错误: " << e.what();
            clearInput();
        }

        if (choice != 0) {
            std::cout << "\n按Enter键继续...";
            clearInput();
        }

    } while (choice != 0);

    return 0;
}
```

