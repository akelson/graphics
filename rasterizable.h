#pragma once

#include "primatives.h"

namespace rasterizable
{

struct LineBase
{
    void init_v(size_t v)
    {
        if (v < cursor(1))
        {
            done_for_v = true;
            return;
        }
        done_for_v = false;
    }

    const Vector<int, 2> dv_du;
    Vector<int, 2> cursor;
    bool done_for_v = false;
};

struct LineGradualPositiveSlope : public LineBase
{
    int find_next_u(int cur_u)
    {
        if (done_for_v) return -1;

        ++cursor(0); // Increment cursor u
        target_dv += dv_du(0);

        if (target_dv > curr_dv)
        {
            ++cursor(1); // Increment cursor v
            curr_dv += dv_du(1);
            done_for_v = true;
        }

        return cursor(0);
    }

    int target_dv{};
    int curr_dv{};
};

struct LineSteepPositiveSlope : public LineBase
{
    int find_next_u(int cur_u)
    {
        if (done_for_v) return -1;

        ++cursor(1); // Increment cursor v
        target_du += dv_du(1);

        if (target_du > curr_du)
        {
            ++cursor(0); // Increment cursor u
            curr_du += dv_du(0);
        }

        done_for_v = true;
        return cursor(0);
    }

    int target_du{};
    int curr_du{};
};

struct LineGradualNegativeSlope : public LineBase
{
    int find_next_u(int cur_u)
    {
        if (done_for_v) return -1;

        ++cursor(0); // Increment cursor u
        ++curr_run_n;

        if (curr_run_n > run_length)
        {
            ++cursor(1); // Increment cursor v
            target_du -= dv_du(1);

            curr_du += run_length * dv_du(0);

            if (target_du < curr_du)
            {
                ++run_length;
            }
            else if (target_du > curr_du)
            {
                --run_length;
            }

            cursor(0) -= run_length + curr_run_n;
            curr_run_n = 0;
            done_for_v = true;
            return -1;
        }

        return cursor(0);
    }

    int curr_run_n{};
    int run_length{};
    int target_du{};
    int curr_du{};
};

}