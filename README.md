# Adventurers

### Autonomous Agents and Intelligent Pathfinding

Adventurers is an academic AI project developed during the second semester of the 2024/2025 academic year at the University of Granada (UGR), as part of the Artificial Intelligence course. It explores how two autonomous agents navigate a grid-based environment with different terrain types, elevations and movement constraints.

## My contributions

- **Reactive behaviour:** designed movement rules for the rescuer and assistant agents, including obstacle avoidance, terrain priorities and interactions between agents.
- **Exploration and mapping:** used sensor observations to update terrain and elevation maps, with visit counters to favour less explored areas and energy management to sustain exploration.
- **Pathfinding:** worked with Dijkstra for the rescuer and A* for the assistant, modelling search states with position, orientation and footwear.
- **Energy-aware planning:** evaluated action costs according to terrain, elevation and movement type to search for low-energy routes.

## Technologies and knowledge acquired

- C++17 and the C++ Standard Library, including priority queues, maps and sets.
- Reactive and deliberative agent behaviour, graph search, state-space modelling, heuristic evaluation and action-cost modelling.
- Sensor-based mapping, resource-aware decision-making, debugging and scenario-based validation on Ubuntu with GCC and CMake.

## Academic framework and attribution

The project was developed using Belkan, the simulation framework supplied by the Department of Computer Science and Artificial Intelligence at UGR. The university provided the engine, graphical interface, sensors, actions, maps, assets and teaching examples. My work focused on the agent behaviours and search strategies, building on those examples.

The Belkan framework is not distributed with this edition. This portfolio overview documents the academic work and is not a standalone executable project. The source files contain selected excerpts of my contributions.

## Simulation screenshots

![Reactive exploration and terrain mapping.](screenshots/reactive-terrain-exploration.png)

Reactive exploration and terrain mapping.

![A* pathfinding.](screenshots/assistant-astar-pathfinding.png)

A* pathfinding.

![Dijkstra pathfinding.](screenshots/rescuer-dijkstra-pathfinding.png)

Dijkstra pathfinding.
