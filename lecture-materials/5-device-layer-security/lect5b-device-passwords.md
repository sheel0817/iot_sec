## 1. Passwords and Hashes in IoT Firmware: Understanding and Securing Local Credentials

In addition to certificates, many IoT devices still rely on passwords to authenticate users (via local interfaces like SSH, serial console, or web UIs). Understanding how passwords and hashes are stored in firmware is essential for both designing secure systems and recognizing common vulnerabilities.

This chapter explains how password hashing works, why it's used, how hashes are stored in firmware (especially Linux-based systems), and what risks arise if an attacker extracts the firmware.

### 1.1 What Is a Password Hash?

A **password hash** is a one-way cryptographic transformation of a password. Instead of storing the password itself, systems store only its hash. During login, the password entered by the user is hashed and compared to the stored hash. If they match, access is granted.

**Key properties of good hash functions for passwords:**

- One-way: cannot be reversed.
- Salted: includes a unique random value to defend against **rainbow table** attacks.
- Slow to compute: to slow down brute-force attacks (e.g., bcrypt, scrypt, Argon2).

### 2. Case Linux

### 2.1 : The /etc/shadow File

In embedded Linux systems, user credentials are typically stored in:

- `/etc/passwd` – Contains usernames and user IDs. Historically stored password hashes here, but now usually replaced by `x`.
- `/etc/shadow` – Stores actual password hashes in the format:

```
username:$id$salt$hash:...
```

The `$id` indicates the hashing algorithm used, e.g.:

- `$1$` – MD5 (weak)
- `$5$` – SHA-256
- `$6$` – SHA-512
- `$y$`, `$2a$`, `$2y$` – bcrypt variants

### 2.2 Real-World Scenario: Firmware Extraction and Password Hash Recovery

Suppose an attacker gains access to a firmware image (e.g., from an OTA update or by dumping flash memory). They extract the file system (often using tools like `binwalk`) and locate `/etc/shadow`.

Now they have the hashes – but not the actual passwords. Still, they can attempt to **crack the hashes** using tools such as:

- **John the Ripper**
- **Hashcat**
- **Hydra** (for brute-force attacks over interfaces)

These tools perform **offline dictionary or brute-force attacks**, hashing large numbers of candidate passwords and comparing them to the stored hash.

**Cracking Example**

Assume `sudo cat /etc/shadow` contains:

```
student:$y$j9T$1hAd2UdnZ9us7u12oqGsw0$qzXFhAOKWBkHXuojfjknjKgVuWAcftRuFUF0QRkOaX8:20186:0:99999:7:::
```

This means the password hash uses bcypt.

To crack it with `John` on Kali:

```
sudo gunzip /usr/share/wordlists/rockyou.txt.gz
john --format=crypt --wordlist=/usr/share/wordlists/rockyou.txt shadow
john --show shadow
```

Or cracking SHA512 with `Hashcat`:

```
hashcat -m 1800 hashfile.txt passwords.txt
```

If a weak password like "admin" or "123456" was used, it will likely be cracked quickly.


### 3. Defenses: How to Protect Password Hashes in Devices

1. **Use Strong Hashing Algorithms**
    
    - Prefer bcrypt, scrypt, or Argon2 over SHA variants.
    - These are intentionally slow and memory-intensive.
        
2. **Enforce Strong Password Policies**
    
    - Reject short, common, or weak passwords at setup.
        
3. **Lock Down the Firmware**
    
    - Enable Secure Boot to prevent tampering.
    - Encrypt firmware images at rest.
    - Remove debug interfaces (UART, JTAG) in production.
        
4. **Remove Hardcoded and Default Passwords**
    
    - Avoid having fixed credentials across devices.
    - Provide unique credentials per device (printed on a sticker or QR).
        
5. **Use Multi-Factor or Certificate-Based Authentication**
    
    - Whenever possible, especially for administrative access.
        
6. **Monitor and Rate Limit Login Attempts**
    
    - Even for local interfaces, prevent brute-force attempts.
        
### Summary: Common Pitfalls in IoT Password Handling

| Vulnerability                                 | Risk                                  |
| --------------------------------------------- | ------------------------------------- |
| Storing passwords in plaintext                | Full compromise if firmware is leaked |
| Using weak or fast hash functions (e.g., MD5) | Easily brute-forced                   |
| Default/shared credentials across devices     | One leak compromises all              |
| No password complexity enforcement            | Easy guessing                         |
| Firmware dump accessible via UART/JTAG        | Enables offline attacks on hashes     |

Understanding how passwords and their hashes are stored in firmware, and how attackers extract and crack them, helps engineers design systems that remain secure even when a device falls into the wrong hands.


## 4. Assignment

Using kali, crack these password hashes
SHA256 (use `Raw-SHA256` format with john):
`ef92b778bafe771e89245b89ecbc08a44a4e166c06659911881f383d4473e94f`
`fc8a83c307bcbd88d7b843213704e54f8fb91cc8f7057b25acdb06f15ea80e83`

commit to your class-assignment repo as `cracked.md`


