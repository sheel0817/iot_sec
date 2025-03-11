# IoT security regulation

## NIS2 and CRA Regulations in IoT Operations
## 1. NIS2 (Network and Information Security Directive 2)
- **Focus**: Operational cybersecurity and risk management for essential and important entities.  
- **Scope**: IoT operators, industrial system managers, and critical infrastructure entities.  

### Key Responsibilities in IoT Operations:

- Cybersecurity Risk Management: Ensuring secure deployment, monitoring, and maintenance of IoT infrastructure.  
- Incident Detection & Response: Detecting cyberattacks, mitigating risks, and ensuring business continuity.
- Supply Chain Security: Evaluating third-party IoT suppliers and enforcing cybersecurity standards in procurement.
- Regulatory Compliance & Reporting:
    - Within 24 hours: Notify national CSIRT of significant cyber incidents.
    - Within 72 hours: Submit an impact report with preliminary findings.
    - Within 1 month: Provide a final forensic analysis and corrective measures.  
**Overall Role in IoT**: NIS2 ensures IoT system resilience by holding operators accountable for security governance, risk management, and cyber incident transparency.

## 2. CRA (Cyber Resilience Act)
- **Focus**: Secure-by-design IoT product security and vulnerability management.
- **Scope**: IoT device manufacturers, software developers, and hardware suppliers.

### Key Responsibilities in IoT Operations:

- **Security-by-Design**: Requiring IoT manufacturers to implement strong security features from production to deployment.
- Vulnerability Management: Continuous monitoring, security updates, and patching for IoT products.
- Transparency & Compliance:
    - Within 24 hours: Notify regulators of actively exploited vulnerabilities.
    - Within 72 hours: Disclose security advisories for affected products.
    - Within 1 month: Provide mitigation measures, such as patches or software updates.  
**Overall Role in IoT**: CRA ensures IoT device security and reliability, preventing insecure products from entering the market and enforcing long-term cybersecurity commitments.


## Scenario Summary: IoT Supplier Complying with CRA & Customer Operating Under NIS2

### Context
- Supplier: AcmeIoT Ltd., a manufacturer of industrial IoT sensors for smart factories. They comply with the Cyber Resilience Act (CRA) by ensuring their devices meet security-by-design principles, vulnerability management, and secure update requirements.
- Customer: ManuTech Inc., an Industrial IoT (IIoT) system operator managing smart manufacturing facilities in the EU. As a medium-sized industrial company, they fall under the NIS2 Directive as an important entity.
- Device: AcmeIoT’s EdgeSense-2000 sensor, deployed in ManuTech’s factories for real-time production monitoring.

### Incident
Exploitation of a Buffer Overflow Vulnerability

A zero-day buffer overflow vulnerability in the EdgeSense-2000 firmware is exploited by an attacker.
The vulnerability allows remote code execution (RCE), enabling the attacker to gain control of the sensor.
The compromised sensor is used as an entry point to infiltrate ManuTech’s industrial network (OT systems).

### Attack Impact

Attackers pivot from the compromised IoT sensor to the Manufacturing Execution System (MES).
Production halts for 4 hours due to system disruption.
Affected factory systems include PLCs controlling robotic assembly lines.
No personal data breach occurs, but the attack causes financial losses and operational downtime.

### Regulatory Reporting

```mermaid
sequenceDiagram
    participant Attacker
    participant EdgeSense-2000 (IoT Device)
    participant ManuTech Inc. (NIS2 Operator)
    participant AcmeIoT Ltd. (IoT Supplier under CRA)
    participant National CSIRT (NIS2 Regulator)
    participant ENISA / National CRA Authority

    Attacker ->> EdgeSense-2000 (IoT Device): Exploits Buffer Overflow Vulnerability
    EdgeSense-2000 (IoT Device) ->> ManuTech Inc. (NIS2 Operator): Sends Malicious Payload (RCE)
    ManuTech Inc. (NIS2 Operator) ->> ManuTech Inc. (NIS2 Operator): Detects Unusual Network Activity
    ManuTech Inc. (NIS2 Operator) ->> National CSIRT (NIS2 Regulator): Initial 24h Incident Notification
    ManuTech Inc. (NIS2 Operator) ->> AcmeIoT Ltd. (IoT Supplier under CRA): Reports Device Compromise
    AcmeIoT Ltd. (IoT Supplier under CRA) ->> ENISA / National CRA Authority: Initial 24h Vulnerability Exploitation Notification
    ManuTech Inc. (NIS2 Operator) ->> National CSIRT (NIS2 Regulator): Detailed 72h Incident Report
    AcmeIoT Ltd. (IoT Supplier under CRA) ->> ManuTech Inc. (NIS2 Operator): Confirms Vulnerability & Provides Advisory
    AcmeIoT Ltd. (IoT Supplier under CRA) ->> ENISA / National CRA Authority: 72h Vulnerability Disclosure Report
    ManuTech Inc. (NIS2 Operator) ->> National CSIRT (NIS2 Regulator): Final 1-month Forensic Report
    AcmeIoT Ltd. (IoT Supplier under CRA) ->> ENISA / National CRA Authority: Final Report & Firmware Patch Release
```
