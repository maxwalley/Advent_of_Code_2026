use crate::input::{DATASET};

mod input;

fn main() {
    use std::collections::HashMap;

    let mut histogram: HashMap<i32, i32> = HashMap::new();

    for x in DATASET {
        let poss_bin = histogram.get_mut(&x);

        match poss_bin {
            None => { histogram.insert(x, 1); },
            Some(bin) => { *bin += 1 }
        }
    }

    //First part
    let mut max_values: [(i32, i32); 3] = [(0, 0), (0, 0), (0, 0)];

    for (value, count) in &histogram {

        if *count > max_values[0].1 {
            max_values[2] = max_values[1];
            max_values[1] = max_values[0];
            max_values[0] = (*value, *count);
        }
        else if *count > max_values[1].1 {
            max_values[2] = max_values[1];
            max_values[1] = (*value, *count);
        }
        else if *count > max_values[2].1 {
            max_values[2] = (*value, *count);
        }
    }

    let total_max = max_values[0].0 * max_values[1].0 * max_values[2].0;

    println!("First part of puzzle = {}", total_max);

    //Second part
    let mut min_values: [(i32, i32); 3] = [(0, i32::MAX), (0, i32::MAX), (0, i32::MAX)];

    for (value, count) in &histogram {

        if *count < min_values[0].1 {
            min_values[2] = min_values[1];
            min_values[1] = min_values[0];
            min_values[0] = (*value, *count);
        }
        else if *count < min_values[1].1 {
            min_values[2] = min_values[1];
            min_values[1] = (*value, *count);
        }
        else if *count < min_values[2].1 {
            min_values[2] = (*value, *count);
        }
    }

    let total_min = min_values[0].0 * min_values[1].0 * min_values[2].0;

    println!("Second part of puzzle = {}", total_min);

}
