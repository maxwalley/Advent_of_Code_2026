use crate::input::{INPUT};

mod input;

fn get_tree_positions(input: &str) -> Vec<(i32, i32)> {
    let mut tree_positions = Vec::new();

    let mut row_index = 0;
    let mut col_index = 0;

    for c in input.chars() {
        match c {
            '#' => {tree_positions.push((row_index, col_index)); col_index += 1},
            '\n' => {row_index += 1; col_index = 0},
            _ => col_index += 1,
        }
    }

    return tree_positions;
}

fn get_num_straight_squares(tree_positions: &Vec<(i32, i32)>) -> i32 {
    let mut num_squares = 0;
    
    for (position_index, position) in tree_positions.iter().enumerate() {

        let mut comp_horizontal_positions = Vec::new();
        let mut comp_vertical_positions = Vec::new();

        //Collect all adjascent horizontal trees
        for comp_horizontal_position in tree_positions.iter().skip(position_index + 1) {

            //Stop iterating once we get to a new row
            if comp_horizontal_position.0 != position.0 {
                break;
            }

            comp_horizontal_positions.push(comp_horizontal_position.1);
        }

        //Collect all adjascent vertical trees
        for comp_vertical_position in tree_positions.iter().skip(position_index + 1) {

            //Add any in the same column
            if comp_vertical_position.1 == position.1 {
                comp_vertical_positions.push(comp_vertical_position.0);
            }
        }

        for adjascent_horizontal_position in &comp_horizontal_positions {
            let horizontal_distance = adjascent_horizontal_position - position.1;
            let adjascent_vertical_position = position.0 + horizontal_distance;

            if comp_vertical_positions.contains(&adjascent_vertical_position) {
                let val_to_try: (i32, i32) = (adjascent_vertical_position, *adjascent_horizontal_position);

                if tree_positions.contains(&val_to_try) {
                    num_squares += 1;
                }
            }
        }
    }

    return num_squares;
}

fn get_num_rotated_squares(tree_positions: &Vec<(i32, i32)>) -> i32 {
    let mut num_squares = 0;
    
    for (position_index, position) in tree_positions.iter().enumerate() {

        //Iterate through all positions that come next
        for comp_position in tree_positions.iter().skip(position_index + 1) {
           
            let vertical_difference = comp_position.0 - position.0;
            let horizontal_difference = comp_position.1 - position.1;

            if horizontal_difference < 0 || vertical_difference <= 0 {
                continue;
            }

            let bottom_left_corner = (position.0 + horizontal_difference, position.1 - vertical_difference);
            let bottom_right_corner = (bottom_left_corner.0 + vertical_difference, bottom_left_corner.1 + horizontal_difference);

            if tree_positions.contains(&bottom_left_corner) && tree_positions.contains(&bottom_right_corner) {
                num_squares += 1;
            }
        }
    }

    return num_squares;
}

fn main() {
    let tree_positions = get_tree_positions(INPUT);

    println!("First part: {}", get_num_straight_squares(&tree_positions));
    println!("Second part: {}", get_num_rotated_squares(&tree_positions));
}
