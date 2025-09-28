#!/bin/bash
#SBATCH --job-name=omp_scheduler_test
#SBATCH --output=Ex8.out
#SBATCH --ntasks=1
#SBATCH --partition=normal
#SBATCH --cpus-per-task=4        # aloque o máximo que você quer usar (8 aqui)
#SBATCH --time=00:05:00
#SBATCH --mem=2G

echo "Rodando com 4 threads"
time ./ex8
