import numpy as np
import glob
import pandas as pd
import matplotlib.pyplot as plt

def read_matrix(filename):
    with open(filename) as f:
        lines = f.readlines()
    n = int(lines[0].strip())
    mat = []
    for line in lines[1:]:
        mat.extend([float(x) for x in line.split()])
    return np.array(mat).reshape(n, n)

def verify_all():
    result_files = glob.glob("C_*_*.txt")
    data = []
    for cfile in result_files:
        parts = cfile.split('_')
        N = int(parts[1])
        threads = int(parts[2].split('.')[0])
        A = read_matrix(f"A_{N}.txt")
        B = read_matrix(f"B_{N}.txt")
        C_prog = read_matrix(cfile)
        C_ref = np.dot(A.astype(np.float64), B.astype(np.float64))

        abs_diff = np.abs(C_ref - C_prog)
        max_abs = np.max(abs_diff)
        mean_abs = np.mean(abs_diff)
        rel_diff = abs_diff / (np.abs(C_ref) + 1e-15)
        max_rel = np.max(rel_diff)

        data.append({
            'N': N,
            'threads': threads,
            'max_abs': max_abs,
            'mean_abs': mean_abs,
            'max_rel': max_rel
        })

    df = pd.DataFrame(data)
    print("Сводная таблица погрешностей:")
    print(df.to_string(index=False))
    df.to_csv("table_res_omp.csv", index=False)

def plot_timings():
    df_time = pd.read_csv("timings_omp.csv")
    plt.figure(figsize=(10,6))
    for thr in df_time['threads'].unique():
        subset = df_time[df_time['threads'] == thr]
        plt.plot(subset['N'], subset['time_sec'], marker='o', label=f'threads={thr}')
    plt.xlabel('N (размер матрицы)')
    plt.ylabel('Время, с')
    plt.title('Зависимость времени от размера матрицы и числа потоков')
    plt.legend()
    plt.grid(True)
    plt.savefig('timings_omp.png')
    plt.show()

if __name__ == "__main__":
    verify_all()
    plot_timings()