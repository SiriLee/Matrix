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
    inline void avoidEmpty() const; //矩阵为空时抛出错误
    void swapRows(int row1, int row2);
    void scaleRow(int row, double scalar);
    void addScaledRow(int targetRow, int sourceRow, double scalar);
    Matrix getSolutionVector(int len, const std::set<int>& fixedUnknowns) const; //特解向量
    Matrix getSolutionVector(int unknown, int len, const std::set<int>& fixedUnknowns) const; //基础解系向量
public:
    //构造函数和析构函数
    Matrix();
    Matrix(int rows, int cols);
    Matrix(int rows, int cols, double initValue);
    Matrix(const std::vector<std::vector<double>>& values);
    Matrix(const Matrix& other);
    ~Matrix();

    //矩阵操作
    Matrix getSubMatrix(int excludedRow, int excludedCol) const;
    Matrix getSubMatrix(int startRow, int endRow, int startCol, int endCol) const;
    Matrix combine(const Matrix&) const; //行数相同的两矩阵合并

    //基本访问器
    int getRows() const;
    int getCols() const;
    double& operator()(int row, int col);
    const double& operator()(int row, int col) const;
    operator std::vector<std::vector<double>>() const;

    //赋值和算数运算
    Matrix& operator=(const Matrix& other);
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
    friend std::istream& operator>>(std::istream& is, Matrix& matrix);

    //矩阵属性
    inline bool empty() const;
    inline bool isSquare() const;
    inline bool isVector() const;    //列向量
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
inline bool equalsZero(double num); //浮点数等于0

#endif // !MATRIX_H