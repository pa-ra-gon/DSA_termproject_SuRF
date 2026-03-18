# SuRF Benchmark - False Positive Rate Comparison

Benchmark so sánh False Positive Rate (FPR) giữa Bloom Filter, SuRF-base và SuRF-real trên các loại query khác nhau.

## 🏗️ Requirements

- **CMake** >= 3.10
- **C++ Compiler** (g++, MSVC, hoặc Clang)
- **Python 3** (visualization)

## 📦 Installation

### 1. Cài đặt C++ dependencies

**Ubuntu/Debian:**

```bash
sudo apt-get install cmake g++ build-essential
```

**macOS:**

```bash
brew install cmake
```

**Windows (MSVC):**

- Download [Visual Studio Build Tools](https://visualstudio.microsoft.com/visual-cpp-build-tools/)
- Hoặc dùng [MinGW-w64 + CMake](https://cmake.org/download/)

### 2. Cài đặt Python dependencies

```bash
pip install -r requirements.txt
```

## 🚀 Build & Run

### On Linux/macOS:

```bash
mkdir build
cd build
cmake ..
make
./run_benchmark
cd ..
python plot.py
```

### On Windows (PowerShell):

```powershell
mkdir build
cd build
cmake ..
cmake --build . --config Release
.\Debug\run_benchmark.exe
cd ..
python plot.py
```

## 📊 Output

- **benchmark_results.csv** - Dữ liệu FPR cho các loại query
- **real_benchmark_rocksdb.png** - Biểu đồ so sánh (log-scale)
