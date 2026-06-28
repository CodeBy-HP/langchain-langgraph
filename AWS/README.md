# AWS Interview Prep - 2 Day Revision Plan

Use this folder as a fast interview notebook. Read the files in order once, then spend most of your time on the cross-question and practical-lab files.

## Day 1: Core Cloud + Common Services

1. Read `01-cloud-core.md`
2. Read `02-iam.md`
3. Read `03-compute-ec2-lambda.md`
4. Read `04-storage-s3.md`
5. Read `05-networking-loadbalancers-api-gateway.md`

Focus: explain how a request moves through AWS, how permissions are checked, how traffic reaches compute, and how data is stored securely.

## Day 2: Containers, Data, AI/ML + Interview Drills

1. Read `06-containers-eks-ecr.md`
2. Read `07-data-dynamodb-sqs.md`
3. Read `08-ai-bedrock-sagemaker.md`
4. Practice `09-scenarios-cross-questions.md`
5. Do or verbally rehearse `10-practical-cli-labs.md`
6. Skim `11-supporting-services.md`

Focus: answer scenario questions without memorizing definitions.

## 30 Second AWS Introduction

AWS is a cloud platform that provides on-demand compute, storage, networking, databases, security, analytics, AI/ML, and deployment services. In interviews, describe AWS as a set of managed building blocks where you design for scalability, security, availability, automation, observability, and cost.

## Must Know Interview Themes

- IAM: authentication, authorization, least privilege, roles, policies, trust policies, explicit deny.
- Networking: VPC, subnets, route tables, internet gateway, NAT gateway, security groups, NACLs.
- Compute: EC2 for server-based workloads, Lambda for event-driven serverless workloads, containers with ECS/EKS.
- Storage: S3 object storage, EBS block storage, EFS shared file storage.
- Databases: DynamoDB key-value/document NoSQL, RDS relational, ElastiCache caching.
- Integration: SQS queues, SNS pub/sub, EventBridge event routing, API Gateway APIs.
- Reliability: multi-AZ, autoscaling, load balancing, health checks, retries, dead-letter queues.
- Observability: CloudWatch metrics/logs/alarms, CloudTrail auditing, X-Ray tracing.
- Security: encryption at rest/in transit, KMS, IAM boundaries, private subnets, secrets management.
- Cost: right-sizing, autoscaling, reserved/savings plans, S3 lifecycle, removing idle resources.
- Supporting services: RDS, Route 53, CloudFront, SNS, EventBridge, Secrets Manager, Systems Manager, AWS Config, GuardDuty.

## Official References

- AWS Well-Architected Framework: https://docs.aws.amazon.com/wellarchitected/latest/userguide/waf.html
- IAM policy evaluation: https://docs.aws.amazon.com/IAM/latest/UserGuide/reference_policies_evaluation-logic.html
- AWS documentation home: https://docs.aws.amazon.com/
