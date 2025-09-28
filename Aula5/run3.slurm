#!/bin/bash
#SBATCH --job-name=omp_scheduler_test
#SBATCH --output=output_omp_schedulers2_dynamic.out
#SBATCH --ntasks=1
#SBATCH --partition=normal
#SBATCH --cpus-per-task=8        # aloque o máximo que você quer usar (8 aqui)
#SBATCH --time=00:05:00
#SBATCH --mem=2G

echo "Rodando dynamic"
export OMP_SCHEDULE="dynamic,4"

echo "Rodando com 1 thread"
export OMP_NUM_THREADS=1
./ex3_omp 10000000

echo "Rodando com 2 threads"
export OMP_NUM_THREADS=2
./ex3_omp 10000000

echo "Rodando com 4 threads"
export OMP_NUM_THREADS=4
./ex3_omp 10000000

echo "Rodando com 8 threads"
export OMP_NUM_THREADS=8
./ex3_omp 10000000
