#include "downward/pdbs/hstar.h"

#include <queue>

#include "downward/heuristic.h"
#include "downward/state.h"
#include "downward/task_proxy.h"
#include "downward/pdbs/state_enumerator.h"
#include "downward/task_utils/task_properties.h"
#include "downward/utils/not_implemented.h"

namespace pdbs {

std::vector<int> compute_hstar_table(
    const ClassicalPlanningTask& task,
    const StateEnumerator& enumerator)
{
    //Adjacency list L
    int number_of_states = enumerator.num_states();
    std::vector<std::vector<std::pair<int, int>>> adjacent_list_L(number_of_states);
    std::vector<int> goal_states;
    std::vector< VariableProxy> changed_facts;
    OperatorsProxy operators = task.get_operators();

    // accessing the goal states
    for (int i = 0; i < number_of_states; i++)
    {
        State current_state = enumerator.get_state(i);
        bool goal = task_properties::is_goal_state(task,current_state);
        if (goal)
        {
            goal_states.push_back(i);
        }
    }

    // filling the adjacency table l
    for (int current_id = 0; current_id < number_of_states; ++current_id){
        State current_state = enumerator.get_state(current_id);
        for (const OperatorProxy& op : operators) {
            bool applicable = task_properties::is_applicable(op,current_state);
            if (applicable)
            {
                State next_state = get_unregistered_successor(current_state,op);
                int next_id = enumerator.get_index(next_state);
                int next_cost = op.get_cost();
                adjacent_list_L[next_id].emplace_back(next_cost,current_id);
            }
        }
    }

   // implementing h star using dijkstra on adjacent_list_l
    std::vector<int> h_star_values(number_of_states,INT_MAX);
    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>
    > pq;

    while (!goal_states.empty())
    {
        int index = goal_states.back();
        goal_states.pop_back();
        pq.emplace(0,index);
        h_star_values[index] = 0;
    }

    while (!pq.empty())
    {
        std::pair<int, int> best_node = pq.top();
        pq.pop();
        int current_cost= best_node.first;
       int current_node = best_node.second;
        if (current_cost > h_star_values[current_node]) {
            continue;
        }
        for (std::pair<int, int>& edge : adjacent_list_L[current_node]) {
            // edge is the pair object
            int weight = edge.first;
            int neighbor = edge.second;
            int cost = weight + current_cost;
            if (cost<h_star_values[neighbor])
            {
                h_star_values[neighbor] = cost;
                pq.emplace(cost,neighbor);
            }
        }
    }
    int size = h_star_values.size();
for (int i = 0; i < size; i++)
{
    if (h_star_values[i]==INT_MAX)
    {
        h_star_values[i] =  Heuristic::DEAD_END;
    }
}
    return h_star_values;
}
} // namespace pdbs
