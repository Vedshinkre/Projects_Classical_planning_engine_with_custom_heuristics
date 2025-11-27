#include "downward/heuristics/ff_heuristic.h"

#include "downward/plugins/plugin.h"
#include "downward/utils/not_implemented.h"
#include "downward/fact_enumerator.h"

#include "downward/heuristics/best_supporter_function.h"
#include "downward/heuristics/max_heuristic.h"
#include "downward/task_utils/task_properties.h"
using namespace std;

namespace ff_heuristic {

class FFHeuristic : public DeleteRelaxedPlanHeuristic {
public:
    FFHeuristic(
        const std::shared_ptr<ClassicalPlanningTask>& task,
        std::shared_ptr<BestSupporterFunction> best_supporter_function);

    /**
     * @brief Returns a delete-relaxed plan paired with its cost, if existent,
     * and std::nullopt otherwise.
     *
     * @note Implementations are allowed to be non-deterministic, i.e., to
     * return different delete-relaxed plans when called multiple times on the
     * same state.
     *
     * @see DeleteRelaxedPlan
     */
    std::optional<DeleteRelaxedPlan>
    compute_relaxed_plan(const State& state) override;
   shared_ptr<BestSupporterFunction> best_supporter_function;
};

// construction and destruction
FFHeuristic::FFHeuristic(
    const shared_ptr<ClassicalPlanningTask>& task,
    std::shared_ptr<BestSupporterFunction> best_supporter_function)
    : DeleteRelaxedPlanHeuristic(task),
   best_supporter_function(best_supporter_function)
{
    // TODO: implement if needed!
    (void)best_supporter_function;
}

std::optional<DeleteRelaxedPlan>
FFHeuristic::compute_relaxed_plan(const State& state)
{
    std::vector<FactPair> opened;
    FactEnumerator fact_enum(task->get_variables());
    int num_index = fact_enum.get_num_facts();
    std::vector<bool> closed(num_index,false);
    std::vector<bool> is_start_state(num_index,false);
    std::vector<bool> relaxed_plan;
    std::vector<OperatorID> un_ordered_plan;
    std::vector<OperatorID> ordered_plan;

    GoalProxy goal = task->get_goal();
    OperatorsProxy operation = task->get_operators();

    for (const FactProxy& start_fact : task->get_state_facts(state)) {
       int index = fact_enum.get_fact_index(start_fact);
        is_start_state[index] = true;
    }
    for (const FactProxy& goal_fact : goal) {
        FactPair goal_pair = goal_fact.get_pair();
        int index2 = fact_enum.get_fact_index(goal_pair);
        bool remove = is_start_state[index2];
        if (!remove)
        {opened.push_back(goal_pair);
        }
    }

    while (!opened.empty())
    {
            FactPair open_now = opened.front();
            opened.erase(opened.begin());
            int index = fact_enum.get_fact_index(open_now);
            if (closed[index]){
                continue;
            }
            closed[index] = true;
            std::optional<OperatorID> best_operator = best_supporter_function->get_best_supporter(open_now) ;
            if (best_operator== std::nullopt)
            {
                return std::nullopt;
            }
            OperatorID op = best_operator.value();
             un_ordered_plan.push_back(op);
            OperatorProxy opera = operation[op];


        for (const FactProxy& precondition_facts : opera.get_preconditions()){
            int bro = fact_enum.get_fact_index(precondition_facts);
            if (!(is_start_state[bro] || closed[bro])){
                FactPair pair = precondition_facts.get_pair();
                opened.push_back(pair);
            }
        }
    }

    relaxed_plan = is_start_state;
    while (!un_ordered_plan.empty())
    {   bool progress = false;
        for (std::vector<OperatorID>::iterator it = un_ordered_plan.begin(); it != un_ordered_plan.end(); ++it)
        {
            OperatorID op = *it;
            OperatorProxy sopera = operation[op];
            bool is_applicable = true;
            for (const FactProxy& precondition_fact :sopera.get_preconditions()) {
                int index = fact_enum.get_fact_index(precondition_fact);
                if (!relaxed_plan[index])
                { is_applicable = false;
                }
            }

            if (is_applicable)
            { int vert = sopera.get_id();
                ordered_plan.push_back(OperatorID(vert));
                for (const FactProxy& effect_fact : sopera.get_effects()) {
                    int tint = fact_enum.get_fact_index(effect_fact);
                    relaxed_plan[tint] = true;
                }
                un_ordered_plan.erase(it);
                progress = true;
                break;
            }

        }
        if (!progress)
        {
            return std::nullopt;
        }
    }
    int total_cost = 0;
    for (OperatorID op_id : ordered_plan) {
        total_cost += operation[op_id].get_cost();
    }

    return DeleteRelaxedPlan{ordered_plan, total_cost};
}

std::unique_ptr<DeleteRelaxedPlanHeuristic> create_hff_heuristic(
    std::shared_ptr<ClassicalPlanningTask> task,
    std::shared_ptr<BestSupporterFunction> best_supporter_function)
{
    return std::make_unique<FFHeuristic>(
        std::move(task),
        std::move(best_supporter_function));
}

class FFHeuristicFeature
    : public plugins::TypedFeature<Evaluator, DeleteRelaxedPlanHeuristic> {
public:
    FFHeuristicFeature()
        : TypedFeature("ff")
    {
        document_title("FF heuristic");

        add_heuristic_options_to_feature(*this, "ff");
        this->add_option<std::shared_ptr<BestSupporterFunction>>(
            "bsf",
            "The best supporter function",
            "hmax_bsf()");

        document_language_support("action costs", "supported");
        document_language_support("conditional effects", "supported");
        document_language_support(
            "axioms",
            "supported (in the sense that the planner won't complain -- "
            "handling of axioms might be very stupid "
            "and even render the heuristic unsafe)");

        document_property("admissible", "no");
        document_property("consistent", "no");
        document_property("safe", "yes for domains without axioms");
        document_property("preferred operators", "yes");
    }

    virtual shared_ptr<DeleteRelaxedPlanHeuristic>
    create_component(const plugins::Options& opts, const utils::Context&)
        const override
    {
        return create_hff_heuristic(
            std::get<0>(get_heuristic_arguments_from_options(opts)),
            opts.get<std::shared_ptr<BestSupporterFunction>>("bsf"));
    }
};

static plugins::FeaturePlugin<FFHeuristicFeature> _plugin;
} // namespace ff_heuristic
