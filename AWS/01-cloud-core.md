# 01 - AWS Cloud Core Concepts

## What Cloud Computing Means

Cloud computing means renting IT resources on demand instead of owning physical servers. AWS provides compute, storage, databases, networking, security, and AI/ML services that can be created and removed through console, CLI, SDK, API, CloudFormation, CDK, or Terraform.

## Regions, Availability Zones, Edge Locations

- Region: a geographic area such as `us-east-1` or `ap-south-1`.
- Availability Zone: an isolated data center group inside a region.
- Edge location: global location used for low-latency delivery, mainly by CloudFront and Route 53.

Interview answer: deploy production workloads across multiple AZs so one data center failure does not take down the full application.

## Shared Responsibility Model

AWS is responsible for security of the cloud: physical data centers, hardware, networking, and managed service infrastructure.

You are responsible for security in the cloud: IAM permissions, application code, data classification, encryption choices, network rules, patching for self-managed systems, and access control.

For managed services, AWS takes more operational responsibility. Example: with EC2 you patch the OS; with Lambda AWS manages the runtime infrastructure, but you still secure code, IAM, environment variables, and triggers.

## Well-Architected Pillars

The six AWS Well-Architected pillars are:

- Operational excellence
- Security
- Reliability
- Performance efficiency
- Cost optimization
- Sustainability

Use these in architecture answers. Example: "I would place EC2 instances in multiple AZs behind an ALB for reliability, use IAM roles and security groups for security, CloudWatch for operations, and autoscaling for performance and cost."

## Common AWS Building Blocks

- VPC: your private network boundary in AWS.
- IAM: identity and permission system.
- CloudWatch: monitoring, logs, metrics, alarms.
- CloudTrail: records API activity for auditing.
- KMS: key management for encryption.
- Route 53: DNS and health-check based routing.
- CloudFront: CDN for global low-latency content delivery.
- Systems Manager: manage EC2 instances, patching, parameters, automation, and secure shell access.

## Internal Flow Example

User opens an application:

1. DNS resolves domain using Route 53.
2. Request reaches CloudFront or an Application Load Balancer.
3. Load balancer checks healthy targets.
4. Request goes to EC2, ECS/EKS service, or Lambda.
5. Application reads/writes data in S3, DynamoDB, RDS, or another service.
6. Logs and metrics go to CloudWatch.
7. Every AWS API call can be audited in CloudTrail.

## Cross Questions

Q: Why use multiple AZs?
A: To avoid single data center failure. A region can have multiple isolated AZs with low-latency links.

Q: Difference between horizontal and vertical scaling?
A: Vertical means increasing one machine size. Horizontal means adding more instances/containers/functions.

Q: What is high availability?
A: Designing a system to keep running when components fail, using redundancy, health checks, failover, and multi-AZ deployment.

Q: What is fault tolerance?
A: The system continues operating even when one or more parts fail, usually through automatic recovery and redundancy.

Official references:

- https://docs.aws.amazon.com/wellarchitected/latest/userguide/waf.html
- https://docs.aws.amazon.com/whitepapers/latest/aws-overview/introduction.html
