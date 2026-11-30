# CEPARCO Integrating Project milestone # 3 (Final): SIMD-BASED AVX2 MATRIX MULTIPLICATION **`PERFORMANCE`**
**Group 5 Members**
- Hernaez, Raeka Estrelle
- Liwanag, Ram Miguel
- Serrano, Paul Rhazzel
- Tiu, Kyle

---
- [Final Implementation](https://github.com/paopaodlsu/CEPARCO_IntegratingProject/blob/main/README.md#ceparco-integrating-project-milestone--3-final-implementation)
- [Mid-Milestone](https://github.com/paopaodlsu/CEPARCO_IntegratingProject#ceparco-integrating-project-milestone--2-mid-milestone)
- [Proposal](https://github.com/paopaodlsu/CEPARCO_IntegratingProject#ceparco-integrating-project-milestone--1-proposal--revised-proposal)
---

# CEPARCO Integrating Project milestone # 3 (Final Implementation)

## Final Implementation Updates 
- <p align="justify"> Added a main menu that allows users to select which matrix multiplication implementation(s) to execute.  </p>
- <p align="justify"> Added a program loop that allows users to enter new matrix dimensions and change their implementation selections without restarting the program.  </p>

---
## Project Specifications
### Matrix Input
* The program accepts two matrices, A and B, with dimensions entered by the user.
* Both matrices are populated with randomly generated single-precision floating-point values.
* Matrix multiplication requires the number of columns of A to match the number of rows of B.
* The program supports both square and rectangular matrices.

### Matrix Multiplication Implementations

The program includes three implementations:
* <p align="justify"> Sequential i-j-k - Uses nested loops in the order of i, j, and k. </p>
* <p align="justify"> Sequential i-k-j - Uses nested loops in the order of i, k, and j. </p>
* <p align="justify"> AVX2 Assembly - Uses AVX2 SIMD instructions and 256-bit YMM registers to process eight single-precision floating-point values simultaneously. Remaining columns that cannot be processed in groups of eight are handled using scalar operations. </p>

### Program Output
* Displays the input matrices and the resulting matrix.
* Shows the execution time of each implementation.
* Calculates the AVX2 speedup compared with both sequential implementations.
  
---
## Program Output and Correctness Check
<p align="justify"> The following screenshots show the program execution, resulting matrices, performance comparisons, and correctness verification for the different test cases. </p>

### Square Matrix Tests
### Small Square Matrix (4 x 4)
<img width="497" height="890" alt="image" src="https://github.com/user-attachments/assets/88bee945-df08-41aa-b535-8c0d21714106" />

### Medium Square Matrix (64 x 64)
<img width="500" height="900" alt="image" src="https://github.com/user-attachments/assets/e8c77867-ec8f-4d4a-af87-35542902d830" />

### Large Square Matrix (256 x 256)
<img width="514" height="900" alt="image" src="https://github.com/user-attachments/assets/1e4fd40f-5c15-4cfe-a3f5-8be71db94c94" />

### Non-Multiple-of-8 Square Matrix
<img width="513" height="954" alt="image" src="https://github.com/user-attachments/assets/e8b20ec7-de2b-4ac4-a0e4-a52d24bdab15" />

### Rectangular Matrix Tests
### Small Rectangular Matrix
<img width="490" height="900" alt="image" src="https://github.com/user-attachments/assets/342771a4-0ea8-4a04-b85c-5202681995d5" />

### Medium Rectangular Matrix
<img width="508" height="957" alt="image" src="https://github.com/user-attachments/assets/17521c8b-61fb-47a9-9b02-b5ef98198b70" />

### Large Rectangular Matrix
<img width="514" height="957" alt="image" src="https://github.com/user-attachments/assets/c726f8dc-11db-47cf-afa2-2a8973360246" />

### Non-Multiple-of-8 Rectangular Matrix
<img width="514" height="954" alt="image" src="https://github.com/user-attachments/assets/69a158d1-4fef-46ed-819b-06b6ae794b8b" />

---
## Comparative Execution Time
<p align="justify"> The following tables present the average execution time of each implementation over 30 runs for different square and rectangular matrix dimensions. </p>

### Square Matrix Tests
|Type              |Matrix Size  |Sequential i-j-k (ms)|Sequential i-k-j (ms)|AVX2 Assembly (ms)|
|:----------------:|:-----------:|---------------------|---------------------|------------------|
|Small             |(4 x 4)      |0.000033 ms          |0.000067 ms          |0.000047 ms       |
|Medium            |(64 x 64)    |0.115273 ms          |0.209757 ms          |0.019317 ms       |
|Large             |(256 x 256)  |16.248833 ms         |13.891413 ms         |2.254607 ms       |
|Non-Multiple-of-8 |(63 x 63)    |0.136027 ms          |0.247760 ms          |0.066187 ms       |

### Rectangular Matrix Tests
|Type              |Matrix A Size|Matrix B Size|Sequential i-j-k (ms)|Sequential i-k-j (ms)|AVX2 Assembly (ms)|
|:----------------:|:-----------:|:-----------:|---------------------|---------------------|------------------|
|Small             |(4 x 3)      |(3 x 5)      |0.000040 ms          |0.000067 ms          |0.000060 ms       |
|Medium            |(64 x 48)    |(48 x 80)    |0.105543 ms          |0.201170 ms          |0.018230 ms       |
|Large             |(256 x 192)  |(192 x 320)  |10.421340 ms         |12.517060 ms         |1.344933 ms       |
|Non-Multiple-of-8 |(64 x 48)    |(48 x 63)    |0.097550 ms          |0.144873 ms          |0.056073 ms       |

---
## Speedup Comparison
<p align="justify"> Speedup is calculated by dividing the execution time of a sequential implementation by the execution time of AVX2 Assembly. A speedup greater than 1.00× indicates that AVX2 is faster, while a value below 1.00× indicates that it is slower. </p>

### Square Matrix Tests
|Type              |Matrix Size  |AVX2 vs. Sequential i-j-k|AVX2 vs. Sequential i-k-j|
|:----------------:|:-----------:|-------------------------|-------------------------|
|Small             |(4 x 4)      |0.71x                    |1.43x                    |
|Medium            |(64 x 64)    |5.97x                    |10.86x                   |
|Large             |(256 x 256)  |7.21x                    |6.16x                    |
|Non-Multiple-of-8 |(63 x 63)    |2.06x                    |3.74x                    |

### Rectangular Matrix Tests
|Type              |Matrix A Size|Matrix B Size|AVX2 vs. Sequential i-j-k|AVX2 vs. Sequential i-k-j|
|:----------------:|:-----------:|:-----------:|-------------------------|-------------------------|
|Small             |(4 x 3)      |(3 x 5)      |0.67x                    |1.11x                    |
|Medium            |(64 x 48)    |(48 x 80)    |5.79x                    |11.04x                   |
|Large             |(256 x 192)  |(192 x 320)  |7.75x                    |9.31x                    |
|Non-Multiple-of-8 |(64 x 48)    |(48 x 63)    |1.74x                    |2.58x                    |

---
## Analysis of Results
### Execution Time and Speedup

<p align="justify"> Generally, the AVX2 assembly implementation is faster than both sequential C versions due to its ability to process eight single-precision floating-point elements in parallel at each vector step. For the 64 × 64 square matrix, AVX2 averages 0.019317 ms, compared with 0.115273 ms for sequential i-j-k (5.97× speedup) and 0.209757 ms for sequential i-k-j (10.86× speedup). For the 256 × 256 square matrix, AVX2 averages 2.254607 ms, while i-j-k takes 16.248833 ms (7.21× speedup) and i-k-j takes 13.891413 ms (6.16× speedup). Rectangular matrices show a similar pattern: AVX2 is 5.79× (vs. i-j-k) and 11.04× (vs. i-k-j) faster on the 64 × 48 by 48 × 80 test, and 7.75× (vs. i-j-k) and 9.31× (vs. i-k-j) faster on the 256 × 192 by 192 × 320 test. Very small cases are the exception to this rule: based on the 4 × 4 (0.71× vs. i-j-k) and 4 × 3 by 3 × 5 (0.67× vs. i-j-k) tests, the AVX2 implementation is noticeably slower. In both cases, the output has fewer than eight columns, so the AVX2 code uses its scalar path for all output columns; setup and call overhead may outweigh the benefits of SIMD. </p>

### Effect of Matrix Size

<p align="justify"> As matrix dimensions grow, the balance shifts from setup overhead toward useful parallel work, giving AVX2 more operations over which to spread its fixed costs. For tiny workloads such as 4 × 4, execution takes only tens of nanoseconds (0.000033 ms to 0.000067 ms), causing even the most insignificant loop and register setup costs to have an impact on the i-j-k implementation being just as fast or faster than the AVX2 implementation. For square matrices, the amount of multiplication work grows approximately with the cube of the matrix dimension. For rectangular matrices, it depends on the product of Matrix A’s rows, Matrix A’s columns, and Matrix B’s columns. At medium (64 × 64) and large (256 × 256) sizes, AVX2’s eight-wide SIMD execution has more work over which to spread its overhead. Larger matrices generally require more computation and memory access, increasing execution time. Scenarios where the dimensions are not multiples of eight, such as 63 × 63, show lower speedups than 64 × 64 since the remaining columns must be handled one at a time instead of in full eight-lane vectors. </p>

### Effect of Loop Ordering

<p align="justify"> The order of the loops affects how the program accesses data in memory, which can also have an effect on the implementation’s speed. In the majority of the test cases, sequential i-j-k performed better than sequential i-k-j, as seen in the 64 × 64 (0.115273 ms vs. 0.209757 ms), 63 × 63 (0.136027 ms vs. 0.247760 ms), 64 × 48 by 48 × 80 (0.105543 ms vs. 0.201170 ms), and 256 × 192 by 192 × 320 (10.421340 ms vs. 12.517060 ms) matrices. However, the 256 × 256 matrix showed the opposite result, with sequential i-k-j finishing faster at 13.891413 ms compared to 16.248833 ms for i-j-k. This shows that changing the matrix dimensions can affect which loop order performs better because of differences in memory access and cache usage. </p>

### Effect of Matrix Shape and Dimensions

<p align="justify"> Matrix shape and dimensions affect how efficiently AVX2 processes data. When the output column count, which equals Matrix B’s column count, is divisible by eight, AVX2 can process the entire output row in groups of eight. The 256 × 192 by 192 × 320 case achieved speedups of 7.75× over i-j-k and 9.31× over i-k-j. For cases with output widths not divisible by eight, the 63 × 63 matrix achieved speedups of 2.06× and 3.74×, while the 64 × 48 by 48 × 63 case achieved 1.74× and 2.58×, respectively. The remaining columns are processed using scalar operations, which may contribute to lower speedups. However, these cases also differ in dimensions and total work. </p>

### AVX2 Remainder Handling

<p align="justify"> The non-multiple-of-8 test cases were included to check how the AVX2 implementation handles output columns that do not fit into complete groups of eight. For example, a matrix with 63 output columns can process 56 columns using seven groups of eight SIMD values. The remaining seven columns are then handled using scalar operations. Although these cases still showed a performance improvement over both sequential implementations, their speedups were lower than some of the other medium and large test cases. This is expected because part of the computation is handled using scalar operations instead of SIMD. </p>

---
## Project Experience and Insights
<p align="justify"> For this integrating project, we implemented and compared two sequential C matrix multiplication methods, using i-j-k and i-k-j loop orders, with an AVX2 assembly implementation. We added input validation, matrix generation, result checking, execution-time measurement, and a menu for selecting an implementation and run count. We also updated the AVX2 routine to accumulate output values in YMM registers across the shared dimension and handle leftover columns with scalar operations.

  Our tests showed that performance depends on the workload. AVX2 was slower for very small matrices, where loop and function-call overhead can outweigh the benefit of processing eight values at once. It was faster for most of our medium and large test cases. The C loop orders also performed differently depending on the matrix dimensions, illustrating how memory-access patterns affect execution time. For AVX2, the output width determines how many columns can be processed in groups of eight; any remaining columns are handled with scalar operations. </p>
---
## AHA moments
- SIMD does not guarantee faster execution time for every input size. Small matrices may not provide enough work to offset the overhead.
- Changing the loop order changes memory-access patterns and can change performance.
- Only the output width determines the AVX2 remainder. It is Matrix B’s column count. Other dimensions can be nonmultiples of eight without creating leftover output columns.

---
## Final Project Demo
### [Final Project Demo Video](https://drive.google.com/file/d/1WiSxwmkvOGEqNuPiPg-_bNs8YZqKGa_a/view?usp=drive_link)

## Source Code
The following section provides a brief description of each source code file used in the project.

* `main.c` – Handles user input, matrix generation, program execution, and output.
* `matrix.c` – Contains matrix-related operations.
* `matrix.h` – Contains matrix declarations and definitions.
* `multiply.c` – Contains the sequential matrix multiplication implementations.
* `avx2.asm` – Contains the AVX2 assembly implementation.

## AI Declaration
ChatGPT and Claude were used to help develop test cases that demonstrate differences in execution time and performance across matrix sizes and implementations.

<br>
<br>
<br>

***
# CEPARCO Integrating Project milestone # 2 (Mid-Milestone)
---
## Things to keep in mind for the final milestone
- DEPENDING ON THE COMPUTER, it was observed that withsmaller matrix sizes (ex. input of 2, 3, 3, 4) The Sequential implementations run significantly faster than the AVX2 implementation, but larger matrix sizes (ex. input of 512, 512, 512, 512) The AVX2 runs significantly faster than the Sequential implementations.
  
---
## Updates:
- Completed the Sequential C and AVX2 matrix multiplication implementations
- Included in the completed implementation (as mentioned in the proposal):
  - Matrix Generation
  - Input Validation
  - Result Verification and Execution time comparisons with calculated speedup

---
## Additions / Changes
- Added a loop that lets users run another matrix multiplication or exit after each run
- Modified the matrix display for larger inputs to show only the first and last few rows and columns
- Added input validation for each dimension and the restart choice

---
## Program Output and Performance Results
The following outputs demonstrate the current functionality of the program and show the performance differences between the implementations using different matrix sizes.

<br>

### Small Matrix Test (2 × 3 and 3 × 4)
AVX2 is slower than the sequential implementations when processing smaller matrices.

<img width="588" height="682" alt="image" src="https://github.com/user-attachments/assets/291483c8-abf2-4c68-ae10-f451e4de40e9" />


### Large Matrix Test (512 × 512)
AVX2 performs faster than both sequential implementations when processing larger matrices.

<img width="589" height="942" alt="image" src="https://github.com/user-attachments/assets/f53c6785-a8b8-4048-bd4b-f615a89ea4ad" />

---
## AHA moments
- AVX2 is not necessarily faster for small matrices because setup and loop overhead can outweigh the benefit of processing eight values at once
- Performance can change as matrix dimensions grow

---
## Remaining Work for the Final Milestone
- Conduct additional performance tests using different matrix dimensions
- Complete the performance comparisons and speedup measurements
- Further examine how matrix size and loop ordering affect execution time
- Finalize the discussion of the results and document the implementation process

---
## Mid-Milestone Video
### [Mid-Milestone Demo Video](https://drive.google.com/file/d/1R9lB85IsJOr3iVS1XoLYjS2lV4I2ta7A/view)
---
## AI Declaration
ChatGPT and Claude were used to assist with project development, debugging, and the development of test cases.

<br>
<br>
<br>

***
# CEPARCO Integrating Project milestone # 1 (proposal / revised proposal)
# Project Title: SIMD-BASED AVX2 MATRIX MULTIPLICATION **`PERFORMANCE`**

# Abstract 
~~Matrix multiplication is a mathematical operation used in various computing applications. This project aims to develop a program that performs matrix multiplication using AVX2 assembly to demonstrate how multiple data values can be processed at the same time. The program will generate two matrices with compatible dimensions and calculate their product using three approaches, two sequential implementations that process the calculations one at a time using different loop orders and a parallel implementation using AVX2 assembly, which allows multiple values to be processed in a single instruction. The results of all three implementations will be checked for correctness, and their execution times will be measured and compared across different matrix sizes. Through this comparison, the project aims to determine how using SIMD affects the execution time of matrix multiplication as the input size increases.~~

  **`Matrix multiplication is a mathematical operation used in various computing applications. This project aims to develop a program that performs matrix multiplication using AVX2 assembly to demonstrate how multiple data values can be processed at the same time. The program will generate two matrices with compatible dimensions and calculate their product using three approaches, two sequential implementations that process the calculations one at a time using different loop orders and a parallel implementation using AVX2 assembly, which allows multiple values to be processed in a single instruction. The results of all three implementations will be checked for correctness, and their execution times will be measured and compared across different matrix sizes. Through this comparison, the project aims to determine how using SIMD affects the execution time of matrix multiplication as the input size increases.`**

# Proposed Project Description 
## a. Input
The program will take in two matrices, A and B, that are populated with single-precision floating-point values. The user will have to input four different dimension inputs: X rows and Y columns for matrix A, and Y rows and Z columns for matrix B. As it is imperative that the number of columns for matrix A and the number of rows for matrix B are equal, error checking will be implemented to ensure that this is enforced. These values will be used to construct the matrices, which will then be filled with randomly generated single-precision floating-point values. 

Example input:
```text 
ENTER MATRIX A ROWS: 2
ENTER MATRIX A COLUMNS: 3
ENTER MATRIX B ROWS: 3
ENTER MATRIX B COLUMNS: 4
```

## b. Proposed Process
###   i. Processes to be Parallelized
  ~~The primary processes that will be parallelized is the multiplication of the matrix elements and the subsequent addition of their products using SIMD-based AVX2 assembly. Because the usual implementation of matrix multiplication in programming will have the computation be looped for each element one by one, execution times may take longer depending on the number of elements to be calculated. As such, parallelizing these processes will definitely increase efficiency by allowing multiple data elements to be processed using less instructions~~
  
  **`The multiplication and accumulation operations in matrix multiplication will be parallelized using AVX2 SIMD instructions. The implementation will process eight single-precision floating-point values simultaneously using 256-bit YMM registers. By processing multiple values in a single instruction, the program aims to reduce the number of instructions required for the computation. The AVX2 implementation will be compared with two sequential C implementations using different loop orders to evaluate the effects of SIMD parallelism on execution time.`**


###   ii.  Related Works and Project Differentiation
  One related work is Performance Evaluation of Matrix-Matrix Multiplications Using Intel’s Advanced Vector Extensions (AVX) by Hassan, Hemeida, and Mahmoud (2016). They studied and tested different programming methods, including inline assembly and intrinsic functions, using C++ compilers. Their results showed that intrinsic functions performed better than inline assembly in their tests, and the Intel compiler generally performed better than the Microsoft compiler. This study is related to our project because it also explores the use of vector instructions for matrix multiplication.

  Another related work is the Basic Linear Algebra Subprograms (BLAS), a library of routines for performing linear algebra operations, including matrix-matrix multiplication. It is relevant to this project because it provides established implementations of the same computational operation.

  ~~Unlike the related study, which focused on comparing programming methods and compilers for AVX-based matrix multiplication, our project will focus on applying AVX2 assembly to matrix multiplication and examining how it affects execution time compared with a sequential implementation. While BLAS provides general-purpose routines for matrix operations, our project focuses on implementing matrix multiplication AVX2 SIMD assembly and comparing its execution time with a sequential implementation. Our objective is to demonstrate what we have learned about SIMD by implementing matrix multiplication using AVX2 assembly and demonstrating how data level parallelism can be used to perform the computation, rather than to outperform existing libraries or implementations~~

  **`Unlike existing implementations of AVX-based matrix multiplication and established libraries such as BLAS, this project will focus on evaluating a specific AVX2 assembly implementation and its performance compared with two sequential C implementations using different loop orders. The sequential implementations will use the loop orders i-j-k and i-k-j to examine how loop ordering and memory-access patterns affect performance. The AVX2 implementation will use row-major matrix storage, 256-bit YMM registers, and SIMD instructions to process eight single-precision floating-point values simultaneously. The project will also examine the effects of handling remaining columns that cannot be processed in groups of eight. Execution times and speedups will be measured across different matrix sizes, with correctness verified using an acceptable floating-point tolerance. The objective is to demonstrate SIMD-based data-level parallelism and evaluate its performance benefits and limitations, rather than to develop a new matrix multiplication algorithm or outperform optimized libraries.`**


###   iii. Parallelization Approach
  ~~To parallelize the processes, the group plans to use packed symmetric operations such as VADDPS and VMULPS to speed up the computational portion of the program. A sequential implementation of matrix multiplication will be made in the main caller program using typical nested loops and basic addition and multiplication operations. This program will serve as a benchmark to test the parallelized program against, as both implementations will be measured for their execution time and how much faster one is compared to the other. Comparisons and observations will be made on how each implementation deals with increasing dimension sizes and in what areas one program trumps the other.~~

  **`The project will implement three versions of matrix multiplication within a single C program: a sequential implementation using the loop order i-j-k, another sequential implementation using the loop order i-k-j, and an AVX2 assembly implementation. The two sequential versions will be used to examine the effects of loop ordering and memory-access patterns, while the AVX2 implementation will demonstrate SIMD-based data-level parallelism.`**

  **`The matrices will be stored in row-major order, with consecutive elements of each row stored next to one another in memory. The row stride of each matrix will equal its number of columns. The AVX2 implementation will use 256-bit YMM registers to process eight single-precision floating-point values simultaneously. Each SIMD lane will calculate a different consecutive column of the output. It will load eight consecutive elements from matrix B, multiply them by a broadcast value from matrix A, and accumulate the partial sums in a vector register while iterating through the shared dimension. Any remaining columns that cannot be processed in groups of eight will be handled using scalar operations.`**

  **`The output matrix will be overwritten with the newly calculated matrix product rather than accumulated with values from previous computations. All three implementations will be tested using the same input matrices and different matrix sizes. Their execution times will be measured and compared, and the speedup of the AVX2 implementation relative to each sequential version will be calculated. The output matrices will also be compared to verify correctness with an acceptable floating-point tolerance.`**

  **`To ensure a fair and controlled performance comparison, all three implementations will be tested using the same input matrices for each matrix size and under the same hardware and testing conditions. The program will test multiple matrix dimensions, including output column counts that are divisible by eight and those that require scalar handling of remaining columns. Each implementation will be executed multiple times for every test size, and the average execution time will be calculated. Timing will cover only the matrix multiplication computation, excluding matrix generation, memory allocation, and output printing. The implementations will be compiled and tested using documented compiler and optimization settings. Their results will be compared using an acceptable floating-point tolerance, and the speedup of the AVX2 implementation will be calculated separately against each sequential implementation using the ratio of the average sequential execution time to the average AVX2 execution time.`**



###   iv. Processes Not to be Parallelized
  Supporting operations like matrix element generation, memory allocation, **`input validation`** and execution time measurement will be **`implemented using standard C operations`**. **`Additionally, two sequential implementations of the matrix multiplication process, using different loop orders, will serve as the basis for comparison with the AVX2 assembly implementation.`** As this project is focused on the acceleration of numerical calculations, these supporting operations do not need to be parallelized in the context of this project. 

## c. Expected Output
**`The program will produce the matrix results after multiplying Matrix A and Matrix B, along with a performance analysis comparing the two sequential implementations with the AVX2 SIMD assembly implementation.`** The output matrix will contain single-precision floating-point values calculated from the two input matrices. The program will also display the execution time of **`all three`** implementations to quantify the performance improvement from SIMD parallelization. It will calculate the speedup ratio by dividing the sequential execution time **`of each sequential implementation`** by the AVX2 execution time. These measurements will be gathered across different matrix sizes to be able to observe how the size of the input matrices affects the performance of the program. Likewise, the program will verify whether the results produced by **`all three`** implementations are equal within an acceptable floating-point tolerance, making sure that the AVX2 implementation will produce correct results while improving computational performance.

Example Output:

~~AVX2 MATRIX MULTIPLICATION~~

~~Matrix A Dimensions: 2 x 3~~
~~GENERATED MATRIX DISPLAYED HERE~~

~~Matrix B Dimensions: 3 x 4~~ 
~~GENERATED MATRIX DISPLAYED HERE~~

~~Resulting Matrix C (A x B):~~
~~RESULTING MATRIX DISPLAYED HERE~~

~~PERFORMANCE COMPARISON
Sequential Execution Time: 0.020 ms
AVX2 Execution Time: 0.015ms  
Speedup: 1.33x~~

~~Result Verification: PASSED (Show passed or failed to check for errors on the output calculations and tolerance.)~~
```
AVX2 MATRIX MULTIPLICATION PERFORMANCE

INPUT MATRICES

Matrix A Dimensions: 2 x 3
Matrix A:
[ 1.0  2.0  3.0 ]
[ 4.0  5.0  6.0 ]

Matrix B Dimensions: 3 x 4
Matrix B:
[  7.0   8.0   9.0  10.0 ]
[ 11.0  12.0  13.0  14.0 ]
[ 15.0  16.0  17.0  18.0 ]

RESULTING MATRIX C (A x B)

[  74.0   80.0   86.0   92.0 ]
[ 173.0  188.0  203.0  218.0 ]

PERFORMANCE COMPARISON

Sequential i-j-k Execution Time:  0.020 ms
Sequential i-k-j Execution Time:  0.016 ms
AVX2 Assembly Execution Time:     0.010 ms

AVX2 Speedup vs. Sequential i-j-k: 2.00x
AVX2 Speedup vs. Sequential i-k-j: 1.60x

CORRECTNESS VERIFICATION

Sequential i-j-k vs. Sequential i-k-j: PASSED
Sequential i-j-k vs. AVX2 Assembly:    PASSED
Sequential i-k-j vs. AVX2 Assembly:    PASSED

All results match within the specified floating-point tolerance.
```
The final project deliverables are as follows:

  1. **`Source code for the two sequential C implementations and the AVX2 assembly implementation of matrix multiplication.`**
  2. Comparison between the **`three`** implementations in terms of execution time and speedup across several dimension sizes
  3. Discussions on effects of matrix size on time efficiency and the effectiveness of SIMD parallelization in improving computational performance
  4. Documentation of the program's functionality, implementation process, and group’s thinking process

# Proposed target implementation platform
  ~~This project will be implemented using C with AVX2 assembly to develop **`all`** the sequential and SIMD-based matrix multiplication implementations. The sequential implementation will serve as the baseline for comparison with the AVX2 implementation, which will use SIMD instructions to perform operations on multiple single-precision floating-point values simultaneously~~
 **`This project will be implemented using C and AVX2 assembly. It will include two sequential C implementations using different loop orders and one SIMD-based AVX2 assembly implementation. The two sequential implementations will serve as baselines for comparison with the AVX2 implementation.`**

  The program will be developed and compiled using Visual Studio 2026 where it will also be  run on. The hardware must include a processor that supports the AVX2 instruction set to ensure the implementation can execute correctly. The program will accept compatible matrices as inputs, calculate their product using **`all three`** implementations, and compare their execution times and numerical values to evaluate the application of data level parallelism

# Mid-project milestones 
  ~~Before the Week 10 demo, we aim to complete the sequential and AVX2 matrix multiplication implementations, including matrix generation and input validation. We will also implement the result verification and execution time comparisons that will be needed to calculate the speedup. The demo should showcase all implementations, verify results, and initial performance measurements using different matrix sizes.~~
  
  **`Before the Week 10 demo, we aim to complete the two sequential C implementations and the AVX2 assembly implementation, including matrix generation and input validation. We will also implement result verification and execution-time comparisons to calculate speedup. The demo should showcase all three implementations, verify their results, and present initial performance measurements using different matrix sizes.`**

# References

[1] Hassan, S. A., Hemeida, A. M., & Mahmoud, A. A. (2016). Performance evaluation of matrix-matrix multiplications using Intel's advanced vector extensions (AVX). Microprocessors and Microsystems, 47(B), 369–374. https://www.sciencedirect.com/science/article/abs/pii/S0141933116302502

[2] Netlib. (n.d.). BLAS (Basic Linear Algebra Subprograms). https://www.netlib.org/blas/

# Pitch Video
[NEW Pitch Video](https://drive.google.com/file/d/1NxirzcALNeDLY3DhmaFLK_0ZPvq0-pyE/view?usp=sharing)

[old Pitch Video](https://drive.google.com/file/d/1FepscfdHG1RATPm2HXv3Bl_DxYlRvLnH/view?usp=sharing)
