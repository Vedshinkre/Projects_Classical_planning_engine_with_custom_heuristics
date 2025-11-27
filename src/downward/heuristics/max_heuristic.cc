#include "downward/heuristics/max_heuristic.h"

// #include <ppltasks.h>

#include "downward/fact_enumerator.h"
#include "downward/heuristics/best_supporter_function.h"

#include "downward/heuristic.h"
#include "downward/state.h"

#include "downward/plugins/plugin.h"

#include "downward/utils/not_implemented.h"
#include "downward/task_utils/task_properties.h"
using namespace std;

namespace max_heuristic {

class HMaxHeuristic : public Heuristic {
public:
    explicit HMaxHeuristic(const std::shared_ptr<ClassicalPlanningTask>& task);

    int compute_heuristic(const State& state) override;
};

class HMaxBestSupporterFunction : public BestSupporterFunction {
public:
    HMaxBestSupporterFunction(
        const std::shared_ptr<ClassicalPlanningTask>& task);
    const std::shared_ptr<ClassicalPlanningTask> task;
    FactEnumerator fact_enum;
    std::vector<std::optional<OperatorID>> best_supporters;


    void compute_best_supporters(const State& state) override;

    std::optional<OperatorID> get_best_supporter(const FactPair& fact) override;
};

// construction and destruction
HMaxHeuristic::HMaxHeuristic(const shared_ptr<ClassicalPlanningTask>& task)
    : Heuristic(task)
{
    // TODO: implement if needed!
}

int HMaxHeuristic::compute_heuristic(const State& state)
{
     if (task_properties::is_goal_state(*task,state))
    {return 0;}
    FactEnumerator fact_list(task->get_variables());
    int count_facts = fact_list.get_num_facts();
    std::vector<int> hurr0(count_facts, INT_MAX);
    std::vector<int> hurr1(count_facts, INT_MAX);
    int cnt = state.size();
    int cool = 1;
    int final_cost = 0;

    // to set the current variables to 0
    for (int i=0; i<cnt; i++)
    {   int current_variable = state[i];
        int current_variable_index = fact_list.get_fact_index(i,current_variable);
        hurr0[current_variable_index] = 0;
    }

    // main code logic
    while (cool != 0)
    {   cool = 0;
        for (int i = 0; i < count_facts; i++)
        { int total_cost = hurr0[i];
            if (hurr0[i] == 0) {
                hurr1[i] = 0;
                continue;
            }
            for (OperatorProxy operation : task->get_operators())
            {   int maxcost_now = 0;
                int cat = 0;
                for (FactProxy effect : operation.get_effects())
                {   int index = fact_list.get_fact_index(effect);
                    if (index == i)
                    {   cat = 1;
                        break;
                    }
                }
                if (cat == 1)
                {
                    for (FactProxy precondition : operation.get_preconditions())
                    {   int mcost_index = fact_list.get_fact_index(precondition);
                        int maxcost_before = hurr0[mcost_index];
                        if (maxcost_before == INT_MAX) {
                            maxcost_now = maxcost_before;
                            break;
                        }
                        if (maxcost_before > maxcost_now)
                        {  maxcost_now = maxcost_before;
                        }

                    }
                    int mincost = operation.get_cost();
                    if (maxcost_now == INT_MAX)
                    {   mincost =  maxcost_now;
                    }
                    else
                    {   mincost = mincost + maxcost_now;
                    }

                    if (mincost < total_cost)
                    {  total_cost = mincost;
                    }
                }
            }
            hurr1[i] = total_cost;
            if (hurr1[i] != hurr0[i]) {
                cool = 1;
            }
        }
        hurr0 = hurr1;

    }
    for (FactProxy goal : task->get_goal())
    {   int goal_index = fact_list.get_fact_index(goal);
        int goal_cost = hurr1[goal_index];
        if (goal_cost > final_cost)
        {  final_cost = goal_cost;
        }
    }
    if (final_cost == INT_MAX)
    {  return DEAD_END;
    }
       return final_cost;
}

HMaxBestSupporterFunction::HMaxBestSupporterFunction(
    const shared_ptr<ClassicalPlanningTask>& task)
    :task(task),
    fact_enum(task->get_variables())
{
    int count_facts = fact_enum.get_num_facts();
    best_supporters.resize(count_facts, std::nullopt);
}

void HMaxBestSupporterFunction::compute_best_supporters(const State& state)
{
    int size = best_supporters.size();
    std::vector<int> hurr0(size, INT_MAX);
    std::vector<int> hurr1(size, INT_MAX);
    int cnt = state.size();
    int cool = 1;

    for (int i=0; i<cnt; i++)
    {   int current_variable = state[i];
        int current_variable_index = fact_enum.get_fact_index(i,current_variable);
        hurr0[current_variable_index] = 0;
    }

    while (cool != 0)
    {   cool = 0;
        for (int i = 0; i < size; i++)
        {   int value = INT_MIN;
            int total_cost = hurr0[i];
            if (hurr0[i] == 0) {
                hurr1[i] = 0;
                continue;
            }
            for (OperatorProxy operation : task->get_operators())
            {   int value2 = 0;
                int maxcost_now = 0;
                int cat = 0;
                for (FactProxy effect : operation.get_effects())
                {
                    int index = fact_enum.get_fact_index(effect);
                    if (index == i)
                    {   cat = 1;
                        break;
                    }
                }
                if (cat == 1)
                {   value2 = operation.get_id();
                    for (FactProxy precondition : operation.get_preconditions())
                    {   int mcost_index = fact_enum.get_fact_index(precondition);
                        int maxcost_before = hurr0[mcost_index];
                        if (maxcost_before == INT_MAX) {
                            maxcost_now = maxcost_before;
                            break;
                        }
                        if (maxcost_before > maxcost_now){
                            maxcost_now = maxcost_before;
                        }
                    }
                    int mincost = operation.get_cost();
                    if (maxcost_now == INT_MAX)
                    {   mincost =  maxcost_now;
                    }
                    else
                    {   mincost = mincost + maxcost_now;
                    }

                    if (mincost < total_cost)
                    {   total_cost = mincost;
                        value = value2;
                    }
                }
            }
            hurr1[i] = total_cost;
            if (total_cost == INT_MAX)
            {  best_supporters[i] = std::nullopt;
            }
            else if (value != INT_MIN) {
                best_supporters[i] = OperatorID(value);
            }

            if (hurr1[i] != hurr0[i]) {
                cool = 1;
            }
        }
        hurr0 = hurr1;

    }

}

std::optional<OperatorID>
HMaxBestSupporterFunction::get_best_supporter(const FactPair& fact)
{
    int index = fact_enum.get_fact_index(fact);
    return best_supporters[index];
}

std::unique_ptr<Heuristic>
create_hmax_heuristic(std::shared_ptr<ClassicalPlanningTask> task)
{
    return std::make_unique<HMaxHeuristic>(std::move(task));
}

std::unique_ptr<BestSupporterFunction>
create_hmax_best_supporter_function(std::shared_ptr<ClassicalPlanningTask> task)
{
    return std::make_unique<HMaxBestSupporterFunction>(std::move(task));
}

class HMaxHeuristicFeature
    : public plugins::TypedFeature<Evaluator, Heuristic> {
public:
    HMaxHeuristicFeature()
        : TypedFeature("hmax")
    {
        document_title("Max heuristic");

        add_heuristic_options_to_feature(*this, "hmax");

        document_language_support("action costs", "supported");
        document_language_support("conditional effects", "supported");
        document_language_support(
            "axioms",
            "supported (in the sense that the planner won't complain -- "
            "handling of axioms might be very stupid "
            "and even render the heuristic unsafe)");

        document_property("admissible", "yes for domains without axioms");
        document_property("consistent", "yes for domains without axioms");
        document_property("safe", "yes for domains without axioms");
        document_property("preferred operators", "no");
    }

    virtual shared_ptr<Heuristic>
    create_component(const plugins::Options& opts, const utils::Context&)
        const override
    {
        return create_hmax_heuristic(
            std::get<0>(get_heuristic_arguments_from_options(opts)));
    }
};

class HMaxBsfFeature
    : public plugins::
          TypedFeature<BestSupporterFunction, BestSupporterFunction> {
public:
    HMaxBsfFeature()
        : TypedFeature("hmax_bsf")
    {
        document_title("Max heuristic best supporter function");

        add_heuristic_options_to_feature(*this, "hmax_bsf");
    }

    virtual shared_ptr<BestSupporterFunction>
    create_component(const plugins::Options& opts, const utils::Context&)
        const override
    {
        return create_hmax_best_supporter_function(
            std::get<0>(get_heuristic_arguments_from_options(opts)));
    }
};

static plugins::FeaturePlugin<HMaxHeuristicFeature> _plugin;
static plugins::FeaturePlugin<HMaxBsfFeature> _plugin2;

} // namespace max_heuristic
