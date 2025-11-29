# include "../../includes/struct/simulation.h"

/*
Initializes all members of the main t_simu structure to NULL or 0.
This must be called immediately after declaring t_simu in main.c
*/
void	init_simu_state(t_simu *simu)
{
    simu->map = NULL;
    simu->mlx_data = NULL; // mlx_data sera alloué et initialisé plus tard
    
    // --- État du joueur et de la simulation (Doivent être 0 ou -1) ---
    simu->x_calc = 0;
    simu->y_calc = 0;
    
    // Position du joueur (initialisée plus tard par init_player_state)
    simu->x_view = 0.0;
    simu->y_view = 0.0;
    
    // Angle et direction
    simu->angle = 0.0;
    simu->dir = 0.0;
    
    // Index de la case (utilisé après le Raycasting)
    simu->index_x = -1;
    simu->index_y = -1;
    
    // Constantes de simulation
    simu->wall_size = 0.0;
    simu->char_size = 0.0;
    simu->coll_radius = 0.0;
}