import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

def plot_from_csv():
    csv_file = 'benchmark_results.csv'
    
    if not os.path.exists(csv_file):
        print("Lỗi: Không tìm thấy file CSV. Bạn phải chạy chương trình C++ (run_benchmark) trước!")
        return

    df = pd.read_csv(csv_file, index_col='Algorithm')
    
    labels = ['Point Query', 'Range Query (Small)', 'Range Query (Large)']

    bloom_filter = np.maximum(df.loc['BloomFilter'].values, 0.001)
    surf_base    = np.maximum(df.loc['SuRF-base'].values, 0.001)
    surf_real    = np.maximum(df.loc['SuRF-real'].values, 0.001)

    x = np.arange(len(labels)) 
    width = 0.25 

    fig, ax = plt.subplots(figsize=(10, 6), dpi=120)

    ax.bar(x - width, bloom_filter, width, label='Bloom Filter', color='#E24A36')
    ax.bar(x, surf_base, width, label='SuRF-base', color='#3498DB')
    ax.bar(x + width, surf_real, width, label='SuRF-real', color='#2ECC71')

    ax.set_yscale('log')
    ax.set_ylim([0.005, 1.5]) 

    ax.set_ylabel('False Positive Rate (log scale)', fontsize=12)
    ax.set_title('Real FPR Comparison on RocksDB Benchmark Logic', fontsize=14)
    ax.set_xticks(x)
    ax.set_xticklabels(labels, fontsize=11)
    ax.legend(fontsize=11)

    ax.grid(axis='y', linestyle='--', alpha=0.7)

    plt.tight_layout()
    plt.savefig('real_benchmark_rocksdb.png')
    print("Đã vẽ biểu đồ thành công từ dữ liệu C++! File: 'real_benchmark_rocksdb.png'")
    plt.show()

if __name__ == "__main__":
    plot_from_csv()

if __name__ == "__main__":
    plot_from_csv()