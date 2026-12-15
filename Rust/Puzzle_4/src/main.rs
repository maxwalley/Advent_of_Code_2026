fn get_pattern(input_string: &str) -> Option<String> {

    for substring_length in 1..input_string.len() + 1 {
        let substring = &input_string[..substring_length];
        let filled_substring = substring.replace('?', "r");
        //println!("substring: {}", substring);

        for start_comp_index in 1 - filled_substring.len() as i32..1 {

            //println!("start index: {}", start_comp_index);

            let mut failed = false;
            
            //Iterate through big string testing each val with the equivalent from substring
            for (index, c) in input_string.chars().enumerate() {
                let comp_string_index = (index as i32 - start_comp_index) % filled_substring.len() as i32;
                let mut comp_string_char = filled_substring.chars().nth(comp_string_index as usize).unwrap();

                if comp_string_char == '?' {
                    comp_string_char = 'r';
                }

                //println!("{} = {}", index, comp_string_index);
                //println!("{} = {}", c, substring.chars().nth(comp_string_index as usize).unwrap());

                if c == '?' {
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
    let test_case_1 = "o??v???y";
    let test_case_2 = "?rv";
    let test_case_3 = "by??by";

    println!("{}", get_pattern(test_case_1).unwrap());
}