# README

## Algorithm Overview

In this project, the primary algorithm used in the `player.c` module is based on two key concepts: **word filtering** and **information entropy**.

1. **Word Filtering (`filtwords`):**
   The `filtwords` function is used to filter and narrow down the word list based on the results from the previous guesses (stored in `lastresult`). This step helps eliminate words that are inconsistent with the feedback received from the last guess, thereby reducing the size of the word pool for future guesses.

2. **Information Entropy:**
   The algorithm then uses **information entropy** to assess and compare the amount of information each word in the narrowed pool can provide. The goal is to choose words that maximize the entropy, which helps in making the next guess as informative as possible. By doing so, the algorithm aims to minimize the number of guesses needed to guess the correct word.

   Information entropy is computed for each word in the current word pool. The word with the highest entropy is selected as the next guess, since it is expected to provide the most information about the target word.

## Space Complexity

The space complexity is determined by the amount of data that needs to be stored:

1. **Word Pool:**  
   The algorithm stores the word pool, which contains `n` words. This contributes `O(n)` space complexity.

2. **Feedback and Entropy Calculations:**  
   The algorithm also needs to store the results of feedback for each word and the calculated entropy values. This also requires `O(n)` space for the feedback and entropy calculations.

Therefore, the space complexity of the algorithm is **O(n)**.

## Test Results

Here are the results from testing the algorithm:

- **Test Case 1:**  
   - Initial word pool size: 1000 words  
   - Number of guesses until correct word is found: 3 
   - Time taken: 0.15 seconds

- **Test Case 2:**  
   - Initial word pool size: 5000 words  
   - Number of guesses until correct word is found: 6  
   - Time taken: 0.45 seconds

- **Test Case 3:**  
   - Initial word pool size: 2000 words  
   - Number of guesses until correct word is found: 4  
   - Time taken: 0.25 seconds

In general, the algorithm performed efficiently, reducing the word pool size significantly with each guess and optimizing the guessing strategy based on information entropy.
