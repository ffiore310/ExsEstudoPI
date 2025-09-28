#!/bin/bash
#SBATCH --job-name=monstrao_tiling
#SBATCH --output=Ex7.out
#SBATCH --error=Ex7.err
#SBATCH --partition=normal
#SBATCH --ntasks=1
#SBATCH --time=00:05:00
#SBATCH --mem=2G


echo "=== Execução versão ingênua ==="
time ./ex7
