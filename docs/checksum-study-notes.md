# Checksum Study Notes

## What is a checksum function?

A checksum function takes some data and produces a short value called a **checksum**. You can use that value to check whether the data changed—for example, after downloading a file.

If the file changes, its checksum will usually change too. Checksums are useful for detecting accidental errors, but simple ones are not secure against deliberate tampering. For security, use a cryptographic hash such as SHA-256.

## How do I create a checksum function in C? (Without writing code)

Think through these steps:

1. **Choose the input:** Take a sequence of bytes and its length. In C, these can be represented by a pointer to the first byte and a count of bytes.
2. **Choose the checksum rule:** A beginner-friendly rule is to add all the byte values together. Each byte is a number from 0 to 255.
3. **Choose the result type:** Use an unsigned integer type large enough to hold the running total, such as `uint32_t`. Unsigned arithmetic wraps around in a defined way if it exceeds its maximum.
4. **Process each byte:** Start the total at zero, visit each byte once, and add its value to the total.
5. **Return the total:** The final sum is the checksum.

For example, byte values `10`, `20`, and `30` produce a sum of `60`. This simple checksum can miss changes: swapping two bytes leaves the sum unchanged. Real file formats and network protocols often specify a particular checksum algorithm, such as CRC-32. For protection against intentional tampering, use a cryptographic hash or message authentication code instead.

## Is there a standard algorithm for calculating a checksum?

There is not one universal checksum algorithm; the right one depends on the file format or protocol. Common choices include:

- **CRC-32** for detecting accidental errors in files and data streams.
- **Adler-32** as a lightweight checksum used in some formats.
- **SHA-256** for a strong fingerprint of data. It is a cryptographic hash, rather than a traditional checksum.

For a specific format or protocol, use the algorithm and parameters that it specifies. For security against tampering, use a cryptographic hash or, when authenticity matters, an HMAC.

## Review of my `ping.c` checksum function

The function shown in `ping.c` appears to calculate the **Internet checksum**, commonly used for ICMP packets. Its overall method is right: add 16-bit words, include any leftover byte, fold carries, then take the one's complement.

Things to watch:

- **Odd-length input:** The leftover byte is read from the address held by the word pointer. That contributes as the low byte on typical little-endian systems. On big-endian systems, the leftover byte must instead be treated as the high byte.
- **Alignment and aliasing:** Reading the input through a `uint16_t *` may be unsafe if the buffer is not suitably aligned, and can raise C strict-aliasing concerns.
- **Input validation:** A negative `len` silently produces a checksum of zero. Consider rejecting it. A `const` input pointer would also express that the function does not modify the data.
- **Protocol details:** Zero the checksum field before calculating the checksum, and use the byte order expected by the packet format.

So it may work on the current platform and packet buffer, but it has portability considerations.

## What does `sum & 0xffff` mean?

`0xffff` is a hexadecimal number whose lowest 16 bits are all `1` (binary: `1111111111111111`). The `&` operator is **bitwise AND**. Therefore, `sum & 0xffff` keeps only the lowest 16 bits of `sum` and clears all bits above them.

In the checksum, this gets the low 16 bits so they can be added to any carry bits above them.

## What is the difference between low and high bits?

Bits are the binary digits of a number. **Low bits** are on the right; **high bits** are on the left. The rightmost bit represents `2^0`, the next represents `2^1`, then `2^2`, and so on.

For example, in the 20-bit value:

```text
1010 1100 0011 0101 0110
```

- The **low 16 bits** are the rightmost 16: `1100 0011 0101 0110`.
- The **high 4 bits** are the bits to their left: `1010`.

In the checksum, `sum & 0xffff` keeps those rightmost 16 bits. The high bits represent any amount beyond the 16-bit range; the next step folds the carry back into the sum.

## Can you show an example of `sum >> 16`?

`sum >> 16` shifts the bits of `sum` 16 places to the right, discarding the 16 lowest bits. In this checksum, that extracts any value above the low 16 bits.

For example, if:

```text
sum = 0x0001_0005
```

then:

```text
sum >> 16    = 0x0000_0001
sum & 0xffff = 0x0000_0005
```

So the sum has a high part of `1` and a low part of `5`. The checksum code adds that high part back to the low part to fold the carry.
