#ifndef UTILITY_H
#define UTILITY_H

// Utility functions for input validation and string handling.
// Used to ensure safe and consistent user input across the system.

int ValidateInput(int min, int max);
std::string ValidateNonEmptyString(const std::string& prompt);
std::string ToUpperCase(std::string text);



#endif