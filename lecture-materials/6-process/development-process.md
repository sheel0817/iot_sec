
# IoT system secure development process

## 1. European Union Cyber Resilience Act (CRA)

### 1.1 Purpose

- Establish a common cybersecurity standard for digital products in the EU.
- Improve baseline security and resilience of hardware and software.
### 1.2 Scope

- Applies to all digital products with direct or indirect data connectivity.
- Includes IoT devices, embedded software, and networked systems.

### 1.3 Key Requirements

| Category                     | Description                                                           |
| ---------------------------- | --------------------------------------------------------------------- |
| **Secure by Design/Default** | Security must be integrated from the start, not added later.          |
| **Vulnerability Management** | Manufacturers must monitor, log, fix, and report vulnerabilities.     |
| **Risk Assessment**          | Developers must perform and document threat analysis.                 |
| **Incident Reporting**       | Security incidents must be reported within 24 hours to ENISA.         |
| **Update Mechanism**         | Devices must support secure, verified software updates.               |
| **CE Marking Compliance**    | Proof of compliance with CRA security requirements required for sale. |

### 1.4 Developer Responsibilities

- Perform threat modeling (e.g., STRIDE).
- Document risks and mitigations.
- Maintain a software bill of materials (SBOM).
- Support post-market updates for vulnerability fixes.

## 2. STRIDE Threat Modeling

### 2.1 Overview

STRIDE is a mnemonic for categorizing security threats. Each letter stands for a common threat type.

| Threat                     | Description                             | Example in IoT Context                                      |
| -------------------------- | --------------------------------------- | ----------------------------------------------------------- |
| **S**poofing               | Pretending to be someone/something else | ARP spoofing in lab demo; or<br>Fake cloud service endpoint |
| **T**ampering              | Altering data or code                   | MITM in lab demo; or<br>Modifying firmware update files     |
| **R**epudiation            | Denying actions without traceability    | Lack of logs or audit trail on device                       |
| **I**nformation Disclosure | Unauthorized data access                | Sniffing unencrypted BLE communication                      |
| **D**enial of Service      | Making a system unavailable             | Overloading device with requests                            |
| **E**levation of Privilege | Gaining higher access rights unlawfully | Exploiting buffer overflow to get root access               |
### 2.2 Where to Apply STRIDE

Apply STRIDE analysis to each of the following elements in a Data Flow Diagram (DFD):

- **External Entities** – e.g., cloud services, mobile apps
- **Processes** – e.g., microcontrollers, local logic
- **Data Stores** – e.g., local EEPROM, cloud database
- **Data Flows** – e.g., BLE communication, Wi-Fi telemetry

Use the STRIDE categories to brainstorm potential threats for each element. For example:

- A data flow might be vulnerable to **Tampering** or **Information Disclosure**.
- A process might be at risk of **Elevation of Privilege**.

### 2.3 Benefits for IoT

- Identifies risks early in the design.
- Enables secure system architecture.
- Fulfills CRA requirement for documented risk assessment.

## 3. OWASP Threat Dragon

### 3.1 Purpose

- Open-source threat modeling tool.
- Designed to visualize systems and identify STRIDE-based threats.
- Helps produce structured security documentation.

### 3.2 Features

- Data Flow Diagram (DFD) modeling
- Auto-generates threats using STRIDE
- Allows annotation of mitigations
- Works offline and in browser

### 3.3 How to Use

1. Create a new model/project.
2. Add components (e.g., device, network, cloud).
3. Add data flows between components.
4. Set trust boundaries.
5. Use tool to auto-generate STRIDE threats.
6. Document mitigations.

### 3.4 CRA Relevance

- Documents risk assessments for compliance.
- Assists with audit-ready security justification.
- Ensures traceability from design to mitigation.

## 4. Practical Application Example

### Case Study: Smart Thermostat (ESP32)

**Components:**

- Device (ESP32)
- BLE to Mobile App
- Wi-Fi to Cloud API
- OTA (Over-The-Air) update server

**Sample Threats:**

| Component     | Threat Type     | Example Threat             | Mitigation                              |
| ------------- | --------------- | -------------------------- | --------------------------------------- |
| BLE Comm      | Info Disclosure | BLE sniffing               | Enable BLE encryption                   |
| OTA Update    | Tampering       | Modified firmware image    | Sign firmware and verify before install |
| Cloud API     | Spoofing        | Impersonation of server    | Use TLS with server certificate pinning |
| Local Storage | Elev. Privilege | Exploiting debug interface | Disable debug UART in production builds |

## 5. Summary

- CRA mandates lifecycle security management for IoT.
- STRIDE offers a practical, structured way to identify and analyze threats.
- OWASP Threat Dragon enables repeatable, documentable threat modeling.
- Mapping threats and mitigations to CRA requirements helps achieve compliance.
- Every IoT product should begin with security analysis and document it for auditability.

## 6. Class Assignment

Create a model of the lab setup (ESP32 sending MQTT data over WiFi over wifi access point to containers) and add threat models for each element.
- Check examples in Threat Dragon
- Consider Status, Score (as calculated using CVSS) and Priority fields

