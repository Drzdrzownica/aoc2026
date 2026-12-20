# My personal solutions to [Advent Of Code 2026](https://adventofcode.com/2026)

As it says on the tin. As the author of the event politely asks in the FAQ not to redistribute parts of the contests, including inputs, in repositories containing solutions, so to find those you have to visit the main website. They are available for free and the account authentication process is straightforward.
My code can be a bit of a mess. I'm planning to clean it up, but it's not a priority.

## Compilation

Compile .cpp files with c++20.
I'm not using many features that require it, but I like to write set.contains() instead of set.find()!=set.end(), because it's more literal, making it obvious what's going on.

## Thoughts, notes, retrospective

I enjoyed participating in general. Most questions felt easy, but not in a boring way (with the exception of the very first day/question). There are lessons learned for me, but most of them are hard to put to words.
I put some additional notes in some question folders, though they're mostly progress reports, so when I improve my code I can keep track of by how much.

### Questions that stood out

- q7b It wasn't even that hard. It's just that I don't remember learning in school about algorithms for solving large systems of linear equations. Maybe I was sick that day? My instincts made me think of matrices and that was a right direction. After learning (or re-learning?) how it's done, I decided against coding it myself and just looked up a suitable python library. I don't consider that cheating; I mean I am already relying on a lot of code written by other people, otherwise I would have been writing this in assembly. I believe that the most important part of the question was realizing that the input can be represented as systems of equations, and that I nailed.

- q10b This one I enjoyed the most. The solution itself wasn't very hard or complicated, but what I really enjoyed the most was chipping away at the computation time. I went from 140 seconds to little over 2. Almost 60x improvement. Each time I lowered the time by a bit, I felt a little proud of myself. Although, at the time of writing, the fastest solution is not a culmination of those incremental gains, but a fruit of a changed approach, I like it all the same. And I'm glad that I finally was able to use the "Meet in the middle" technique. I read about it some time ago, but never found a problem where it could be useful. Too bad it didn't end up in the final solution.

- q11b This one was an actual challenge. Easy in retrospect, but it took me some effort. First I tried just running the commands backwards, as the question conditioned me to do it that way. That wasn't fast enough, so I tried to collapse the input into something with an equivalent answer but of a smaller size. That was interesting, and I leave that program as a separate .cpp file. I enjoyed making my code run faster and faster, even though it eventually didn't lead anywhere. I realized quite quickly that I could run instructions forwards on intervals, but I was hesitant to do so because I didn't see how it would help. Only when writing in order to use the "meet in the middle" approach did I realize that it would have dramatically better time complexity. Also, I liked many small realizations this question brought forth, like the fact that applying x=a-x twice cancels itself out.

- q12 The only question I did not manage to solve. I have ideas but nothing solid. I tried a few times to approach it, and I probably will keep trying, but it has been a few days, so I think it's about time to admit defeat. Still, what an interesting question. It gave me a lot to think about. I might keep trying or try to look up the solution. We'll see.
