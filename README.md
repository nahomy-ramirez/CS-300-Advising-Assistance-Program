# CS 300 - Advising Assistance Program - Portfolio Reflection 

## Project Overview

Throughout CS 300, I worked on solving problems involving how information is stored, organized, searched, and retrieved. In Project One, I compared different data structures, including vectors, hash tables, and binary search trees, to understand how their runtime and memory requirements affect performance. In Project Two, I applied what I learned by developing a course-planning program for ABC University. The program allows users to load course information, view the courses in alphanumeric order, and look up individual courses along with their prerequisites.

## How I Approached the Problem

My approach was to first understand what information the program needed to manage and what users should be able to do with it. I then considered how different data structures could handle those requirements and how their performance would change as the amount of information increased. Understanding data structures is important because the way information is organized can affect how quickly a program performs operations such as searching, inserting, and sorting. A solution that works with a small amount of information may not be as efficient when the amount of data grows, so choosing an appropriate structure is an important part of software development.

## Overcoming Challenges

One of the challenges I encountered was making sure the course information loaded correctly and that the program handled invalid data. I needed to account for issues such as duplicate course numbers, missing course names, and prerequisites that did not exist in the course list. I also had to make sure users could not search for or display courses before loading the data. Working through these situations helped me understand the importance of testing more than just the program's expected input. I learned to consider what could go wrong and provide appropriate messages instead of allowing the program to continue with incomplete information.

## How This Project Expanded My Approach to Software Development

This course helped me look beyond simply getting a program to work and consider why one solution might be better than another. Before working with different data structures, I mostly focused on how to accomplish the task. Comparing vectors, hash tables, and binary search trees made me pay more attention to runtime, memory usage, and how a program might perform as its data grows. It also helped me understand that there is not always one structure that works best for every situation. The requirements of the program should guide those decisions.

## Writing Maintainable, Readable, and Adaptable Code

I have become more aware of how much organization and readability matter when writing code. In Project Two, I separated the program into functions for loading courses, finding courses, displaying course information, and printing the sorted course list. I also used comments to explain important sections and included validation to help prevent incorrect information from being processed. One decision I made was to sort a copy of the course vector rather than changing the original data. This allowed the program to display courses in the required order while keeping the stored information unchanged. Going forward, I want to continue writing programs with clear functions, meaningful names, and input validation so that they are easier to understand, troubleshoot, and modify as requirements change.
