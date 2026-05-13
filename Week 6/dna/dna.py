import csv
import sys


def main():

    if len(sys.argv) != 3:
        print("Usage: python dna.py databases/(small or large db of STR of individuals).csv sequences/(sequence number# of DNA).txt")
        return 1


    rows = [] #creates list
    with open(sys.argv[1]) as file:
        reader = csv.DictReader(file)
        for row in reader:
            rows.append(row)


    with open(sys.argv[2]) as file:
        text = file.read()


    STR_matches = {}
    for str in list(rows[0].keys())[1:]:
        STR_matches[str] = longest_match(text, str)


    for row in rows:
        match = True
        for str in STR_matches:
            if int(row[str]) != STR_matches[str]:
                match = False
                break
            else:
                match = True
        if match == True:
            print(row["name"])
            return 0


    print("No Match")
    return 1


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in sequence, return longest run found
    return longest_run


main()

