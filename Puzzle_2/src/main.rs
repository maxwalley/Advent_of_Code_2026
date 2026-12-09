use crate::input::{INPUT};

mod input;

fn decode_colour_char(colour: char) -> i32 {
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

fn main() {
    let mut total_distance = 0;
    let mut previous_val = 0;

    for (index, colour_char) in INPUT.chars().enumerate() {
        let decoded_val = decode_colour_char(colour_char);

        if index == 0 {
            previous_val = decoded_val;
            continue;
        }

        total_distance += decoded_val - previous_val;

        if decoded_val <= previous_val {
            total_distance += 6;
        }
        previous_val = decoded_val;
    }

    println!("Result of first part is: {}", total_distance);
}
