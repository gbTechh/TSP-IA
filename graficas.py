import matplotlib.pyplot as plt
import numpy as np

def plot_genetic_algorithm_results(filename='ag_data.txt'):
    """
    Grafica los resultados del algoritmo genético
    """
    try:
        # Leer datos del archivo
        data = np.loadtxt(filename, skiprows=1)  # Saltar encabezado
        generaciones = data[:, 0]
        promedio_fitness = data[:, 1]
        mejor_fitness = data[:, 2]
        
        # Crear la gráfica
        plt.figure(figsize=(12, 8))
        
        # Graficar promedio y mejor fitness
        plt.plot(generaciones, promedio_fitness, 'b-', label='Promedio de Fitness', linewidth=2)
        plt.plot(generaciones, mejor_fitness, 'r-', label='Mejor Fitness', linewidth=2)
        
        # Configurar la gráfica
        plt.xlabel('Generación', fontsize=14)
        plt.ylabel('Fitness', fontsize=14)
        plt.title('Evolución del Algoritmo Genético (Minimización)', fontsize=16)
        plt.legend(fontsize=12)
        plt.grid(True, alpha=0.3)
        
        # Mejorar apariencia
        plt.tight_layout()
        
        # Mostrar estadísticas
        print("=== ESTADÍSTICAS DEL ALGORITMO GENÉTICO ===")
        print(f"Generaciones: {int(max(generaciones)) + 1}")
        print(f"Mejor fitness inicial: {mejor_fitness[0]:.6f}")
        print(f"Mejor fitness final: {min(mejor_fitness):.6f}")
        print(f"Mejora total: {((mejor_fitness[0] - min(mejor_fitness))/mejor_fitness[0]*100):.2f}%")
        print(f"Promedio fitness inicial: {promedio_fitness[0]:.6f}")
        print(f"Promedio fitness final: {promedio_fitness[-1]:.6f}")
        
        # Encontrar la generación donde se alcanzó el mejor fitness
        idx_mejor = np.argmin(mejor_fitness)
        print(f"Mejor fitness alcanzado en la generación: {int(generaciones[idx_mejor])}")
        
        # Guardar la gráfica
        plt.savefig('genetic_algorithm_evolution.png', dpi=300, bbox_inches='tight')
        print("\nGráfica guardada como 'genetic_algorithm_evolution.png'")
        
        # Mostrar la gráfica
        plt.show()
        
        # Crear segunda gráfica: Convergencia (últimas 20 generaciones)
        if len(generaciones) >= 20:
            plt.figure(figsize=(10, 6))
            ultimas_gen = generaciones[-20:]
            ultimos_promedio = promedio_fitness[-20:]
            ultimos_mejor = mejor_fitness[-20:]
            
            plt.plot(ultimas_gen, ultimos_promedio, 'b-', label='Promedio de Fitness', linewidth=2)
            plt.plot(ultimas_gen, ultimos_mejor, 'r-', label='Mejor Fitness', linewidth=2)
            
            plt.xlabel('Generación', fontsize=14)
            plt.ylabel('Fitness', fontsize=14)
            plt.title('Convergencia del Algoritmo Genético (Últimas 20 Generaciones)', fontsize=16)
            plt.legend(fontsize=12)
            plt.grid(True, alpha=0.3)
            plt.tight_layout()
            
            plt.savefig('genetic_algorithm_convergence.png', dpi=300, bbox_inches='tight')
            print("Gráfica de convergencia guardada como 'genetic_algorithm_convergence.png'")
            plt.show()
        
    except FileNotFoundError:
        print(f"Error: No se encontró el archivo '{filename}'")
        print("Asegúrate de ejecutar primero el programa en C++")
    except Exception as e:
        print(f"Error al procesar los datos: {e}")

if __name__ == "__main__":
    plot_genetic_algorithm_results()