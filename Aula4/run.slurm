#!/bin/bash
#SBATCH --job-name=busca
#SBATCH --output=busca_%j.out
#SBATCH --error=busca_%j.err
#SBATCH --partition=monstrao
#SBATCH --ntasks=1
#SBATCH --time=00:02:00
#SBATCH --mem=2G

echo "=== Execução da busca linear ==="
./busca linear

echo "=== Execução da busca aleatoria ==="
./busca aleatoria

echo "=== Execução da busca hibrida ==="
./busca hibrida

echo "=== Execução da busca com filtro ==="
./busca filtro