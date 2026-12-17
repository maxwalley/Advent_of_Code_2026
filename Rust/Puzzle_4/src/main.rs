use crate::input::{INPUT};

mod input;

fn set_char(s: &mut String, n: usize, new: char) {
    if let Some((i, old)) = s.char_indices().nth(n) {
        s.replace_range(i..i + old.len_utf8(), &new.to_string());
    }
}

fn get_pattern(input_string: &str) -> Option<String> {

    for substring_length in 1..input_string.len() + 1 {
        let substring = &input_string[..substring_length];

        for start_comp_index in 1 - substring.len() as i32..1 {

            let mut filled_substring = substring.to_string();

            let mut failed = false;
            
            //Iterate through big string testing each val with the equivalent from substring
            for (index, c) in input_string.chars().enumerate() {
                let comp_string_index = (index as i32 - start_comp_index) % filled_substring.len() as i32;
                let comp_string_char = filled_substring.chars().nth(comp_string_index as usize).unwrap();

                if c == '?' {
                    continue;
                }
                else if comp_string_char == '?' {
                    set_char(&mut filled_substring, comp_string_index as usize, c);
                    continue;
                }
                else if c != comp_string_char {
                    failed = true;
                    break;
                }
            }

            if !failed {
                return Some(filled_substring.to_string());
            }
        }
    }
    return None;
}

fn main() {
    let mut total_length = 0;

    for input_val in INPUT {
        total_length += match get_pattern(input_val) {
            Some(val) => val.len(),
            None => 0
        }
    }

    println!("First part solution: {}", total_length);

    let mut combined_input: String = "".to_string();

    for input_val in INPUT {
        combined_input.push_str(input_val);
    }

    println!("Second part solution: {}", get_pattern(&combined_input).unwrap().len());
}