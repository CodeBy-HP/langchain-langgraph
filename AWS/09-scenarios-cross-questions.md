# 09 - Scenario Based Cross Questions

Practice these out loud. The goal is not one-line definitions; the goal is to show how you reason.

## Scenario 1: Deploy a Web Application

Question: How would you deploy a scalable web app on AWS?

Strong answer:

Use Route 53 for DNS, CloudFront if global/static caching is needed, ALB for HTTP/HTTPS routing, EC2 Auto Scaling Group or ECS/EKS service in private subnets across multiple AZs, RDS Multi-AZ or DynamoDB for data, S3 for static assets, IAM roles for permissions, Secrets Manager for secrets, CloudWatch for monitoring, and CI/CD for deployment.

Follow-up: Why private subnets?
Answer: Backend compute should not be directly exposed. Only ALB is public.

Follow-up: How do you handle failure?
Answer: Multi-AZ, health checks, autoscaling, backups, retries, DLQ, alarms, and rollback.

## Scenario 2: API With Lambda

Question: Build an API without managing servers.

Strong answer:

Use API Gateway HTTP/REST API integrated with Lambda. Lambda uses an execution role for DynamoDB/S3 access. Store data in DynamoDB. Add Cognito/JWT/Lambda authorizer for auth. Use CloudWatch logs and alarms. Use DLQ or destinations for async parts.

Follow-up: What about cold starts?
Answer: Keep package small, choose runtime carefully, avoid heavy initialization, increase memory if CPU-bound, use provisioned concurrency for strict latency.

## Scenario 3: File Upload System

Question: Users upload files. How do you design it?

Strong answer:

Generate pre-signed S3 upload URLs from backend. User uploads directly to S3. S3 event triggers Lambda or SQS for processing. Store metadata in DynamoDB/RDS. Use S3 lifecycle, encryption, bucket policy, malware scanning if needed, and CloudFront for downloads.

Follow-up: Why pre-signed URL?
Answer: Users upload securely without giving them AWS credentials or passing large files through backend servers.

## Scenario 4: Order Processing System

Question: Orders must not be lost and workers may fail.

Strong answer:

API writes order to database and sends message to SQS. Workers process messages idempotently. Configure visibility timeout, retries, and DLQ. Use CloudWatch alarms on queue depth and DLQ. For strict ordering, use FIFO queue with message group ID.

Follow-up: Why idempotency?
Answer: Standard SQS can deliver messages more than once, and retries can happen after failures.

## Scenario 5: Containerized Microservices

Question: You have Dockerized services. How will you run them?

Strong answer:

Push images to ECR. Run on ECS for simpler AWS-native orchestration or EKS if Kubernetes is required. Use ALB ingress/routing, service autoscaling, IAM task roles or IRSA, CloudWatch logs, secrets from Secrets Manager, and private subnets.

Follow-up: EKS pod cannot access S3.
Answer: Check IRSA/service account annotation, IAM role trust policy, policy permissions, pod environment, node/network access, and S3/KMS policy.

## Scenario 6: DynamoDB Design

Question: Design a DynamoDB table for user orders.

Strong answer:

Start with access patterns. If we need orders by user sorted by time, use partition key `USER#id` and sort key `ORDER#timestamp`. Add GSI only for extra access patterns such as order lookup by status or merchant. Avoid scans in production paths.

Follow-up: What is hot partition?
Answer: Too many reads/writes to same partition key. Fix by distributing keys or adding write sharding.

## Scenario 7: Secure AWS Account

Question: What security steps would you take?

Strong answer:

Use IAM Identity Center/MFA, least privilege roles, no root usage, CloudTrail enabled, GuardDuty/Security Hub if available, S3 Block Public Access, encryption with KMS, private subnets, security groups, Secrets Manager, Config rules, and regular access review.

## Scenario 8: Debug 5xx Errors

Question: Users get 5xx from your AWS app. What do you check?

Strong answer:

Check CloudWatch metrics/logs, ALB target health, application logs, recent deployments, CPU/memory, database connections, Lambda errors/timeouts, API Gateway execution logs, security groups, NACLs, dependency errors, and throttling.

## Rapid Fire Questions

Q: What is ARN?
A: Amazon Resource Name, unique identifier for AWS resources.

Q: What is KMS?
A: Key Management Service for creating and controlling encryption keys.

Q: What is CloudTrail?
A: Audit log of AWS API calls.

Q: What is CloudWatch?
A: Metrics, logs, alarms, dashboards, and events/observability.

Q: What is VPC peering?
A: Private network connection between two VPCs.

Q: What is Transit Gateway?
A: Hub for connecting multiple VPCs and on-prem networks.

Q: What is NAT Gateway?
A: Allows private subnet resources to initiate outbound internet traffic.

Q: What is Route 53?
A: Managed DNS service with routing policies and health checks.

Q: What is CloudFront?
A: CDN that caches content at edge locations.

Q: What is Secrets Manager?
A: Managed secret storage with rotation support.
