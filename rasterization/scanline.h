#ifndef RASTERIZATION_SCANLINE_H
#define RASTERIZATION_SCANLINE_H

#include "geometry/primatives.h"

namespace rasterization::scanline
{

struct LineBase
{
    const Vector<int, 2> dv_du;
    Vector<int, 2> cursor;
    bool done_for_v = false;

    void init_v(size_t v)
    {
        if (v < cursor(1))
        {
            done_for_v = true;
            return;
        }
        done_for_v = false;
    }
};

/**
 * Line with positive gradual slope.
 * 
 * To avoid floating point arithmetic and division the slope is stored as
 * a ratio.
 * 
 * Each scanline should contain n pixels and since n is not necessarily a whole
 * number the actual number of pixels plotted might change from scanline to scanline.
 * 
 * (n/1) = (du/dv) => dv * n = du
 * 
 * As we plot pixels across along the scanline we accumulate the quanity dv * n.
 * Initially dv * n < du, when dv * n >= du it is time to increment v becore
 * continuing. The quantity dv * dn is then decreased by du.
 */
struct LineGradualPositiveSlope
{
    const Vector<int, 2> dv_du;
    Vector<int, 2> cursor;
    bool done_for_v = false;

    // Accumulated dv * n
    int dv_times_n{};
    
    /**
     * Initialize rasterization for the current raster line v.
     */
    void init_v(size_t v)
    {
        // If the cursor starts after the current v then there is nothing to do for
        // this raster line.
        if (v < cursor(1))
        {
            done_for_v = true;
            return;
        }
        done_for_v = false;
    }

    /**
     * Find the next u that should be plotted.
     */
    int find_next_u(int cur_u)
    {
        if (done_for_v) return -1;

        ++cursor(0); // Increment cursor u
        dv_times_n += dv_du(0); // Accumulate dv * n

        if (dv_times_n >= dv_du(0))
        {
            ++cursor(1); // Increment cursor v
            dv_times_n -= dv_du(1); // subtract du
            done_for_v = true;
        }

        return cursor(0);
    }
};

struct LineSteepPositiveSlope : public LineBase
{
    int target_du{};
    int curr_du{};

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
};

struct LineGradualNegativeSlope : public LineBase
{
    int curr_run_n{};
    int run_length{};
    int target_du{};
    int curr_du{};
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
};

}

#endif // RASTERIZATION_SCANLINE_H