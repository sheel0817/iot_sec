

## 1. Common Vulnerabilities and Exposures (CVE)

**CVE** is a standardized list of publicly disclosed cybersecurity vulnerabilities. Each CVE entry identifies a specific vulnerability in software or hardware, providing a unique identifier and a brief description. This system facilitates information sharing across organizations and tools, ensuring that security measures can be uniformly applied.​

The **Common Vulnerability Scoring System** (**CVSS**) quantifies the severity of security vulnerabilities through a Base Score, which is derived from two main subscores: the Exploitability Score and the Impact Score. These subscores reflect different aspects of the vulnerability's characteristics and collectively determine the overall Base Score.​

The **Exploitability Score** reflects the ease with which a vulnerability can be exploited, while the **Impact Score** assesses the potential consequences on confidentiality, integrity, and availability. Each of these subscores also ranges from 0 to 10. The CVSS formula integrates these subscores to calculate the overall Base Score, which also ranges from 0 to 10.

**CVSS Vector:** is a textual representation that encapsulates the values assigned to each metric used in calculating the Base Score. It provides a concise summary of the vulnerability's attributes. For example, a vector might look like:​

`AV:N/AC:L/PR:N/UI:N/S:U/C:H/I:H/A:H`

- **Attack Vector (AV):** The context by which vulnerability exploitation is possible (e.g., Network, Adjacent Network, Local, Physical).
- **Attack Complexity (AC):** The conditions beyond the attacker's control that must exist to exploit the vulnerability.    
- **Privileges Required (PR):** The level of privileges an attacker must possess before successfully exploiting the vulnerability.​
- **User Interaction (UI):** Whether exploitation requires user interaction.
- **Scope (S)**: Whether the vulnerability leads to broader system compromises (e.g. scope is Changed, not Unchanged)
- **Confidentiality (C):** The degree to which data confidentiality is compromised.
- **Integrity (I):** The extent of unauthorized data modification.​
- **Availability (A):** The impact on system availability and performance.


**To Do**: 
Document your work into your repo `/lecture-assignments/lect3-vulnerabilities.md`
The iotsec lab setup consists of following software items:  
	- ERX: Ubiquiti EdgeOS v2.0.9-hotfix.7  
	- ESP: Espressif ESP_IDF v5.4  
	- RaspberryPi major components:   
		- RaspiOS (debian bookworm) linux kernel 6.6.74  
		- docker 28.0.1  
1. Check vendor (ubiquiti, espressif) related CVE's using https://www.cvedetails.com/ search. Anything that is related to lab setup? 
2. Check vendor page https://docs.espressif.com/projects/esp-idf/en/latest/esp32/security/vulnerabilities.html as well. How does this page comply with EU CRA requirements?
3. Check CVEs related to raspi kernel version in https://www.cvedetails.com/version-list/33/47/4/Linux-Linux-Kernel.html and from that summary version summary page  proceed to to list of vulnerabilities. Sort the vulnerabilities according to CVSS rating. Look at the first 3 highest rated vulnerabilities:
	  - Check with AI whether each vulnerability is relevant for the iot sec lab setup. Summarize the results, relevant or not?
## 2.Common Weakness Enumeration (CWE)

CWE categorizes common software and hardware weaknesses that can lead to vulnerabilities. While CVE focuses on specific instances of vulnerabilities, CWE addresses the underlying issues that cause these vulnerabilities. By understanding these weaknesses, developers and security professionals can implement practices to prevent potential security flaws.​

**To Do**:  
4. Each of the three vulnerabilities above had CWE links. Follow links to definition page in https://cwe.mitre.org/ and summarize "Potential Mitigations" for each CWE to your md document.  
5. Study "Demonstrative Examples" for each CWE. Select the best example to add to your md.  

## 3. MITRE ATT&CK

The MITRE Adversarial Tactics, Techniques, and Common Knowledge (ATT&CK) framework is a comprehensive knowledge base detailing adversary tactics and techniques based on real-world observations. It outlines the various methods attackers use to infiltrate and exploit systems, organized into matrices covering different stages of an attack. This framework aids organizations in understanding and anticipating potential threats, enhancing threat intelligence, and improving defensive strategies.​

**To Do:**  
6. To have a look at lab3 topic that is MITM attack by ARP poisoning, look at https://attack.mitre.org/ and "Collection" technique "Adversary-in-the-middle", sub-technique "ARP Cache Poisoning". What are the recommended mitigations against ARP poisoning attacks?  

## 4. MITRE D3FEND

D3FEND is a knowledge graph of cybersecurity countermeasures designed to complement the ATT&CK framework. While ATT&CK focuses on offensive tactics and techniques, D3FEND provides corresponding defensive techniques and strategies. It offers guidance on how organizations can defend against known attack methods, effectively bridging the gap between understanding attacks and implementing defenses.

**To Do:**  
7. To continue studying ARP poisoning case, check  https://d3fend.mitre.org/ and choose ATT&CK Lookup with "ARP".  Choose T1557.002 to see possible system-wide mitigations against ARP attacks. What technologies may be used to detect ARP poisoning? List to your md document.  

## 5. Summary

- A **CVE** identifies a specific vulnerability.​ Vulnerabilities are ranked using **CVSS**.
- This vulnerability can be traced back to a **CWE**, which explains the underlying weakness that allowed the vulnerability to exist.​    
- Attackers may exploit these vulnerabilities using specific tactics and techniques outlined in the **MITRE ATT&CK** framework.​
- To counter these attack methods, organizations can implement defensive measures detailed in the **MITRE D3FEND** framework.

