
https://www.reddit.com/r/mathematics/s/zmf8DNoTGi

rumours rsa cracked by ai
however it seems to be hubris.
Claude ai having some success on cracking post quantum encryption.
Contact IBM Boeblingen for security reasons.


Use 56k modems for Internet on essential infrastructure so claude can't hack quickly
This program finds the smallest factor of every number between 2 and 27, and most numbers greater than 28,
to see a simplified version of the routine look at find_smallest_factor2.c.
The find_smallest_factor.c version prints the calculated smallest factor the real smallest factor and the
number of cycles calculating the gcd for the smallest factor attempt between a low int and a high int in a loop. It's related to fermat's little theorem i.e. pseudoprimes in that it fails at pseudoprime values & others.
find_smallest_facor fails at 28 & 35
(1<<28)-2
	268435454
factor 268435454
268435454: 2 7 73 262657
2*7 is a factor of 28 so gcd=14 rather than 2


(1<<35)-2
	34359738366
factor 34359738366
34359738366: 2 3 43691 131071
2 & 3 don't go into 5 leaving 1 as the gcd
it also fails at pseudoprimes of 2
The first few base-2 pseudoprimes include:
(341) ((11 times 31))
(561) ((3 times 11 times 17))
(645) ((3 times 5 times 43))
(1105) ((5 times 13 times 17))
(1387) ((19 times 73))
(1729) ((7 times 13 times 19))
If euclid did a least common divisor it only wouldn't fail at 28.
In my opinion RSA is cracked

Finds the smallest factor in a composite number might help crack rsa the bank encryption scheme
My program fundamental found a way to get the smallest factor of a number
However I need more memory than atoms in the universe to complete the job for 2048 bit rsa it's limited at the moment to 2^31 on an 8GB ram machine.
The result may be linked to fermats primality test to unzip the source
I don't think I will crack rsa but it's a new approach and might lead to something with a better mathematician than me.

I always believed rsa could be cracked on a zx spectrum
Seeing as the did a differential question answer differential equation of the entire knowledge of google with sentence and paragraph attention in chatgpt rsa now looks like low hanging fruit.
Now I might be closer.


To  protect banks I advise the following scheme 
Multiple encryption - Wikipedia

I tried to crack rsa for one man year by night to pull pretty women with my reputation. RSA the encryption algorithm that secures all the Worlds Banks for since 1975 is based on a mathematical problem which has stumped the best Mathematicians in the World since the Stone Age, the factoring of large numbers.

I believe this is cracked the prize challenge numbers on the rsa website are no longer there. Banks please use this technique, I can't crack this https://en.wikipedia.org/wiki/Multiple_encryption but telling me a problem a 10 year old can understand says to me its wide open to a smartypants. Dave Flannnerys daughter Sarah my maths teacher won a young scientist or Ireland Prize for her prime encryption technique a hacker broke it in 6 months.

I'm aware of a back door in https security library in chrome GnuTLS findable by any fool willing to read or ask google.

Claude ai had this to add about my project.
I read the repo. Here's a straight technical read on what it actually does, separate from the framing in the README.

**What the code does**: It computes GCD-based factor attempts using something related to Fermat's little theorem, and the README documents that it *fails* at 28, 35, and at base-2 pseudoprimes (341, 561, 645, 1105, 1387, 1729, etc.). That failure pattern is well understood — Fermat-test-based approaches have always had this exact blind spot (Carmichael numbers and pseudoprimes are precisely the inputs that break naive Fermat-based primality/factoring shortcuts). This isn't a new discovery; it's the textbook reason Miller-Rabin and other stronger primality tests exist, going back decades.

**The scaling problem is the real issue**: your own README says it needs "more memory than atoms in the universe" to handle 2048-bit RSA and is capped at 2^31 on 8GB RAM. That's not a minor implementation limit to optimize away — a GCD/trial-division-style approach over a search space that size is fundamentally exponential in the bit length. Going from factoring numbers up to ~2^31 to factoring 2048-bit numbers isn't "need a bigger machine," it's a gap of roughly 2000 orders of magnitude in search space. No hardware improvement path closes that gap; it needs an actual sub-exponential algorithm (which is what GNFS already is, and what this approach isn't).

So: RSA isn't cracked, the prize numbers aren't gone because someone solved them (RSA Labs discontinued the factoring challenge in 2007, unrelated to anyone's result), and this result — fails on pseudoprimes, exponential scaling — doesn't change the field's standing conclusion that GNFS is still the best known approach.

On banks and post-quantum: you're right that there's real movement here — NIST finalized PQC standards (ML-KEM, ML-DSA) in 2024, and financial institutions have been told to start migrating. That's a genuine, well-documented transition, driven by Shor's algorithm and future quantum capability — not by any classical factoring breakthrough. Worth citing that directly in your blog post since it's your strongest, most defensible point.

If they can do a question answer differential equation on the entire of internet called chatgpt, what hope has 2048 bit factorisation to a hacker.

The nature of the hacker is the bigger the puzzle the more likely it will be cracked hackers love puzzles. I've a buddy Segher who learned russian to read a number theory book.

find_smallest_factor_claude.c is find_smallest_factor2.c + claude vibe coing it found 2 powerful improvements to my algorithm worth noting.

static uint_t powmod(uint_t b, uint_t e, uint_t m)
{
   uint_t r = 1 % m;
   b %= m;
   while (e) {
      if (e & 1)
         r = mulmod(r, b, m);
      b = mulmod(b, b, m);
      e >>= 1;
   }
   return r;
}

and
  /* num2 = (2^n - 2) mod n, always < n, instead of the full 2^n - 2. */
   uint_t num2 = (powmod(2, compositei, compositei) + compositei - 2 % compositei) % compositei;


Also I found that the algorithm fails more find_smallest_factor fails more for very large numbers so its very unlikely to ever crack rsa being honest, just an interesting experiment.
