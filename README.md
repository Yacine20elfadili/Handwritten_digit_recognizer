# Handwritten_digit_recognizer

## Word
hello everyone , i hope that you are doing well .

i am very exited not just about this project but about the fact that i will not be using ai to generatemy code .
lately  ,i have been watching a guy on YouTube that do just coding  , @HirschDaniel , and he was just coding in pure C .
The fact that amazes me , from the perspecive of someone (me) that have been using ai more times than a day  , is that he does not use AI at all .
That made me realize how much fun coding is !! made me also realize how much fun AI stole for me .

So , i decided to do , after a very long time , my first project hand coded with no ai (not 100% but 90% hahah)

so what is the project about ? well , it is about ai , funny , but i am going to build a model or neural network , or whatever the name is , that take image as input and tell me what digit is this image represent , from 0 to 9 .

this is acually have been done looooong ago , but it does not matter n most of them uses python , and for me python is like a cheat code for C .
i did not say python is a bad language , it is a very great programming language .

the problem with python is that if i use it i am not gonna learn anything , it makes coding easy and that is not what i want now!!!

i never heard of anyone did this in C , but i did not hear it was unpossible .
I do not care if I fail or succeed , cuz at least i tried .

and i think i am doing a progress !!

## How to use 

well , i am just starting so there is no actual modell here , but the first step i have to do is to make training data for the ai i am gonna train , cuz for training you need to give numbers not images or whatever .

this MVP C code (imageToFlattenList.c) , it just when you have it a jpg image  , it will give in return a .bin file that have all the image pixels data the ai needs .

so to run , you have to install a C compiler , gcc

go to https://www.msys2.org/ and download "msys2-x86_64-20251213.exe" that is for windows and double click it for the installation.

then open the windows start menu and open MSYS2 UCRT64 terminal

then run this 
```bash 
pacman -Syu
```
and wait for the installation then run this after 
```bash 
pacman -S mingw-w64-ucrt-x86_64-gcc
```
and wait for the installation 
(and if the terminal windows closed ant any part of the instalation , just reopen it and redo the command)

after that 
Open Windows Settings → Search "Environment Variables" → click "Edit the system environment variables"
Click "Environment Variables" → under "System variables", find Path → click "Edit"
Click "New" and add: C:\msys64\ucrt64\bin
Click OK on all dialogs

now you should close all the terminal windows you have + all the opened code editors 

after reopenning a terminal check 
```bash 
gcc --version
```
and the output shall be like
(
gcc (Rev11, Built by MSYS2 project) 15.2.0
Copyright (C) 2025 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
)

then you can navigate to the .c file path and run 
```bash 
gcc imageToFlattenList.c -o imageToFlattenList.exe
```
and 
after preparing a jpg image beforhand 
run
```bash 
./imageToFlattenList.exe test.jpg
```

 - the initial commit is a program that can only work with one image as an argument
 - the sec commit  ,the program work with only folder that have direct images in them with no folder between them , it can have multiple folder as agruments
 - the third commit is (maybe) the final change in the imageToFlattenList.c , cuz this c file have done it prupose . this commit can be pointed (as arguments) to a file or an image jpg or both , as many files and folder you want , and it will return you the .bin files for each collection of images in the 'out' folder structured like the original structure 

 ## WorkFlow
i did the Step 1 , now i need to do the step 2.
  1. Step 1 — The Image Becomes Numbers
    A 28×28 grayscale image is just a grid of 784 pixels. Each pixel has a value from 0 (black) to 255 (white). The very first thing i do is flatten that grid into a single list of 784 numbers, turning my 2D image into a 1D vector. Then i normalize it by dividing every value by 255, so all my numbers are between 0.0 and 1.0. Neural networks train much better with small numbers close to zero than with big numbers like 200 or 255.
    So my input is literally just: x = [0.02, 0.0, 0.91, 0.45, ...] — a list of 784 floats. Nothing more.

  2. Step 2 — Reading My .bin Files and Understanding What i Actually Have
    Before anything else, i need to be crystal clear about the shape of my data. Each .bin file contains 22 images stacked back to back. Each image is 28×28 pixels, flattened to 784 floats. So each .bin file is exactly 22 × 784 = 17,248 floats in a row — no separators, no headers, just raw bytes.
    When i load digit 0's bin file into memory, i get a giant array of 17,248 floats. The first 784 floats are the first image of a zero, the next 784 are the second image of a zero, and so on. i need to mentally (and in code) think of this as a matrix with shape 22 rows × 784 columns, where each row is one training sample.
    Across all 10 digit classes, i have 22 × 10 = 220 total training samples. Each sample is a vector of 784 numbers. Each sample also has a label, which is just the integer 0 through 9 telling me which digit it represents. So my complete training dataset is really two things held together: the pixel data matrix (220 × 784) and the label vector (220 × 1).

  3. Step 3 — Designing My Network Architecture
    i need to decide how many layers my network has and how many neurons are in each layer before i write a single line of training code. For MNIST with a small dataset like mine, a simple two-layer network is perfect.
    Think of it this way: my input is 784 numbers wide. My output needs to be 10 numbers wide (one probability per digit). i need at least one layer in between — the hidden layer — that learns to detect patterns. A good size for the hidden layer is 128 neurons. Not too small that it can't learn anything, not so large that it memorizes everything without generalizing.
    So my full architecture is: 784 → 128 → 10.
    This means my network has two sets of weights and biases. The first weight matrix W1 has shape 128 × 784 — 128 neurons, each connected to all 784 inputs. The first bias vector b1 has shape 128 × 1. The second weight matrix W2 has shape 10 × 128 — 10 output neurons, each connected to all 128 hidden neurons. The second bias vector b2 has shape 10 × 1.
    In total, my network has (128 × 784) + 128 + (10 × 128) + 10 = 100,480 + 128 + 1,280 + 10 = 101,898 learnable parameters. Every one of those numbers will be adjusted during training.

  4. Step 4 — Weight Initialization (This Matters More Than i Think)
    Before training starts, every weight in my network needs a starting value. i might think "just set them all to zero" but that is actually a fatal mistake. Here is why: if every weight starts at zero, then every neuron in the hidden layer produces the exact same output, computes the exact same gradient, and updates to the exact same value. They all stay identical forever. This is called the symmetry problem — my 128 neurons become 1 neuron repeated 128 times, and my network learns nothing useful.
    The correct approach is to initialize weights randomly but carefully. The standard method for ReLU networks is called He initialization (named after Kaiming He). The formula is:
    $$W \sim \mathcal{N}\left(0,\ \sqrt{\frac{2}{n_{in}}}\right)$$
    This means i draw each weight from a normal distribution with mean 0 and a standard deviation of sqrt(2 / number_of_inputs_to_that_layer). For W1 that's sqrt(2/784) ≈ 0.05. For W2 that's sqrt(2/128) ≈ 0.125. The 2 in the numerator is specifically because of ReLU — since ReLU kills half the neurons (the negative ones), i need to compensate by making the initial values a bit larger to keep the signal from dying out as it flows forward.
    Biases are safe to initialize to zero because the weights being different already breaks the symmetry.

  5. Step 5 — The Forward Pass in Full Detail
    The forward pass is the journey a single input takes from my 784 raw pixel values all the way to 10 output probabilities. Let's walk through it for one image.
    i start with my input vector x, which is a column vector of shape 784 × 1. i perform the first linear transformation: Z1 = W1 · x + b1. This gives me a vector of shape 128 × 1. Each value in Z1 is the weighted sum of all 784 inputs plus a bias for that neuron. At this point these are raw, unbounded numbers — they could be anything from very negative to very positive.
    Then i apply ReLU elementwise to every single value in Z1: A1 = max(0, Z1). The result A1 is still shape 128 × 1, but now every negative value has been clamped to zero. This is my hidden layer's output — 128 activated values that represent what the network "detected" in the input.
    Then i perform the second linear transformation: Z2 = W2 · A1 + b2. This gives me a vector of shape 10 × 1. These 10 numbers are my logits — raw scores for each digit class. A higher logit means the network leans toward that digit, but they're not probabilities yet.
    Finally i apply Softmax to convert those logits into proper probabilities. For each position i from 0 to 9:
    $$p_i = \frac{e^{Z2_i}}{\sum_{j=0}^{9} e^{Z2_j}}$$
    The result p is a vector of 10 values that all add up to exactly 1.0. If p[7] = 0.92, my network is saying it is 92% sure this image is a seven.
    One practical note: when computing Softmax, i should subtract the maximum value of Z2 from all logits before exponentiating — e^(z - max(z)) instead of e^z. This does not change the result mathematically (the max cancels out in the fraction) but it prevents numerical overflow since e^500 is a number so large most computers cannot represent it.

  6. Step 6 — The Loss Function
    After the forward pass i have my 10 predicted probabilities. Now i need to measure how wrong they are compared to the true label. This is the job of the Cross-Entropy Loss.
    First, i need to convert my integer label (say the number 3) into a one-hot vector — a vector of 10 zeros with a single 1 at the index of the correct class. So label 3 becomes [0, 0, 0, 1, 0, 0, 0, 0, 0, 0]. This is the "perfect" probability distribution — 100% confidence in the right answer.
    The cross-entropy loss for a single sample is:
    $$L = -\sum_{i=0}^{9} y_i \cdot \log(p_i)$$
    Where y is my one-hot vector and p is my predicted probabilities. Because y is one-hot, all terms except the correct class are zero, so this simplifies to:
    $$L = -\log(p_{correct})$$
    That's it. Just the negative log of how much probability i assigned to the right answer. The behavior of this function is beautifully intuitive: log(1) = 0 so a perfect prediction gives zero loss. As my predicted probability for the correct class drops toward zero, -log(p) shoots toward infinity. The network is punished severely for being confidently wrong.
    For a batch of multiple samples, i average the loss across all of them. This single number is my training signal — the one value that everything else depends on.

  7. Step 7 — Backpropagation
    This is the most mathematically intense step, but if i understood the forward pass, i already have 90% of what i need. Backpropagation is just the chain rule of calculus applied backwards through my network. Its only job is to compute ∂L/∂W for every weight matrix — in plain English: "how much does the loss change if i nudge each weight slightly?"
    i work backwards, starting from the loss and moving toward the input.
    Output layer gradients first. i need ∂L/∂Z2 — how sensitive is the loss to the pre-softmax logits? When cross-entropy loss and softmax are combined (as they almost always are), this derivative has a famously clean form:
    $$\frac{\partial L}{\partial Z2} = p - y$$
    Where p is my predicted probabilities and y is the one-hot true label. That's it — just subtract the one-hot vector from the predictions. If my network predicted 0.92 for class 7 and the true label was class 7, then ∂L/∂Z2[7] = 0.92 - 1.0 = -0.08. For all wrong classes, it's just the predicted probability itself since y is zero there. This gradient tells me: "push the correct class's logit up, push all others down."
    From ∂L/∂Z2 i can derive everything else for the output layer. The gradient with respect to W2 is:
    $$\frac{\partial L}{\partial W2} = \frac{\partial L}{\partial Z2} \cdot A1^T$$
    And the gradient with respect to b2 is just ∂L/∂Z2 itself (or its average across the batch).
    Hidden layer gradients next. To go one layer deeper, i need to "pass the error signal back through W2." i compute:
    $$\frac{\partial L}{\partial A1} = W2^T \cdot \frac{\partial L}{\partial Z2}$$
    This tells me how much each of the 128 hidden neurons contributed to the final error. But A1 came from Z1 through ReLU, so i need one more step — the ReLU derivative. The derivative of ReLU is beautifully simple: it is 1 where the input was positive, and 0 where the input was zero or negative. So:
    $$\frac{\partial L}{\partial Z1} = \frac{\partial L}{\partial A1} \odot \mathbb{1}[Z1 > 0]$$
    The ⊙ symbol means elementwise multiplication, and 𝟙[Z1 > 0] is just a vector of ones and zeros — one where Z1 was positive during the forward pass, zero everywhere else. This is why i need to remember Z1 from the forward pass — i need it here.
    Finally, the gradient with respect to W1 is:
    $$\frac{\partial L}{\partial W1} = \frac{\partial L}{\partial Z1} \cdot x^T$$
    And the gradient with respect to b1 is ∂L/∂Z1.

  8. Step 8 — Weight Update (Gradient Descent)
    Now i have gradients for all four parameter arrays: W1, b1, W2, b2. The update rule is the same for all of them:
    $$W \leftarrow W - \eta \cdot \frac{\partial L}{\partial W}$$
    Where η is my learning rate — a small scalar i choose, typically something like 0.01 or 0.001. The gradient points in the direction of steepest increase of the loss, so subtracting it moves me toward lower loss.
    The learning rate is one of the most important choices i make. Too large (like 1.0) and my weights will overshoot the minimum and bounce around chaotically, never converging. Too small (like 0.000001) and training will technically work but take so long it's practically useless. For my small dataset, 0.01 is a reasonable starting point to experiment with.

  9. Step 9 — The Training Loop
    Everything above describes what happens for one sample or one batch. Training means repeating this entire process — forward pass, loss, backprop, weight update — many times over my full dataset. One full pass through all 220 samples is called an epoch. i'll run many epochs — maybe 100 or 200 for a dataset this small.
    The typical structure is: shuffle my training data at the start of each epoch (so the network doesn't memorize the order), then loop through all 220 samples either one at a time or in small batches, compute the forward pass and backprop for each, and update the weights. After each epoch, compute the accuracy on my training data to track progress. i should see the loss go down and the accuracy go up over time. If the loss stops decreasing, something is wrong — my learning rate might be too low, my weights might have been initialized badly, or there's a bug in my gradient calculations.
    The most important sanity check i can do is this: before training at all, my untrained network should get roughly 10% accuracy on MNIST because it's guessing randomly among 10 classes. If my accuracy starts much lower than 10%, or the loss explodes to infinity in the first few steps, i have a bug. Fix that before training further.
