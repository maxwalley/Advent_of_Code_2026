use std::collections::HashMap;

use crate::input::{INPUT};

mod input;

fn decode_colour_char(colour: &char) -> i32 {
    match colour {
        'r' => return 1,
        'o' => return 2,
        'y' => return 3,
        'g' => return 4,
        'b' => return 5,
        'v' => return 6,
        _ => panic!()
    }
}

fn looping_distance_from(start: i32, end: i32) -> i32 {
    let mut distance = end - start;

    if end <= start {
        distance += 6;
    }

    return distance
}

fn main() {
    use std::collections::HashMap;

    let mut total_distance = 0;
    let mut previous_val = 1;

    for colour_char in INPUT.chars() {
        let decoded_val = decode_colour_char(&colour_char);

        total_distance += looping_distance_from(previous_val, decoded_val);

        previous_val = decoded_val;
    }

    println!("Result of first part is: {}", total_distance);

    let mut histogram = HashMap::new();

    for colour_char in INPUT.chars() {
        let poss_bin = histogram.get_mut(&colour_char);

        match poss_bin {
            None => { histogram.insert(colour_char, 1); },
            Some(bin) => { *bin += 1 }
        }
    }

    total_distance = 0;

    let mut current_val = 'r';

    while histogram.len() > 0 {
        let mut max_dis_colour = '_';
        let mut max_dis_colour_dis = 0;

        for (colour, _) in &histogram {
            let distance = looping_distance_from(decode_colour_char(&current_val), decode_colour_char(colour));

            if distance > max_dis_colour_dis {
                max_dis_colour = *colour;
                max_dis_colour_dis = distance;
            }
        }

        total_distance += max_dis_colour_dis;
        current_val = max_dis_colour;

        total_distance += (histogram[&current_val] - 1) * 6;

        histogram.remove(&current_val);
    }

    println!("Result of second part is: {}", total_distance);
        
}
