# 11 - Supporting AWS Services You Should Know

These services often appear in cross-questioning even if they are not the main topic.

## RDS

Amazon RDS is managed relational database hosting for engines such as MySQL, PostgreSQL, MariaDB, Oracle, and SQL Server.

Know these points:

- Multi-AZ improves availability by maintaining a standby in another AZ.
- Read replicas help read scaling, not automatic write scaling.
- Automated backups and snapshots help recovery.
- Use security groups, private subnets, encryption, and Secrets Manager.
- For serverless-style relational workloads, mention Aurora Serverless where appropriate.

Common cross-question: RDS is slow. What do you check?

Answer: slow queries, indexes, CPU/memory/IOPS, connection count, locks, storage latency, read/write split, instance size, parameter group, and CloudWatch/RDS Performance Insights.

## CloudWatch

CloudWatch is used for metrics, logs, alarms, dashboards, and operational visibility.

Examples:

- EC2 CPU alarm.
- Lambda error and duration metrics.
- API Gateway 4xx/5xx metrics.
- SQS queue depth alarm.
- Application logs from EC2/ECS/EKS/Lambda.

Interview point: CloudWatch tells you what is happening; CloudTrail tells you who did what in AWS APIs.

## CloudTrail

CloudTrail records AWS API activity. It is used for auditing, security investigation, and compliance.

Example: if an S3 bucket policy changed, CloudTrail can show which principal made the API call and when.

## KMS

KMS manages encryption keys.

Know these terms:

- AWS managed key: created/managed by AWS for a service.
- Customer managed key: created and controlled by you.
- Key policy: controls access to the KMS key.
- Envelope encryption: data key encrypts data; KMS protects the data key.

Common cross-question: S3 access allowed but object decrypt fails.

Answer: IAM/S3 permission may be fine, but the user also needs permission to use the KMS key, such as `kms:Decrypt`.

## Secrets Manager and Parameter Store

Secrets Manager stores secrets such as database passwords and supports rotation.

Systems Manager Parameter Store stores configuration and can also store secure strings.

Use Secrets Manager for credentials that need rotation. Use Parameter Store for app configuration and simpler secure parameters.

## SNS

SNS is pub/sub messaging. One message can fan out to multiple subscribers such as SQS, Lambda, HTTP endpoints, email, or SMS.

Use SNS when multiple systems must react to the same event.

## EventBridge

EventBridge is an event bus for routing events from AWS services, SaaS apps, and custom applications.

SNS vs EventBridge:

- SNS is simple fanout.
- EventBridge is better for event routing, filtering, scheduling, and event-driven architectures.

## Route 53

Route 53 is AWS managed DNS.

Routing policies:

- Simple routing
- Weighted routing
- Latency-based routing
- Failover routing
- Geolocation/geoproximity routing

Common cross-question: How do you route users to healthy endpoint?

Answer: Use Route 53 health checks with failover routing, or use load balancer health checks behind DNS.

## CloudFront

CloudFront is a CDN. It caches content at edge locations to reduce latency and origin load.

Common uses:

- Serve static assets from S3.
- Cache API responses.
- Add TLS certificate with ACM.
- Use WAF for common web protections.
- Keep S3 private using Origin Access Control.

## WAF and Shield

AWS WAF protects web apps using rules for IPs, headers, paths, rate limits, SQL injection patterns, and common attack signatures.

AWS Shield provides DDoS protection. Shield Standard is included automatically; Shield Advanced is for enhanced protection and response.

## AWS Config

AWS Config records resource configuration and checks compliance against rules.

Example: detect public S3 buckets, unrestricted security groups, or unencrypted volumes.

## GuardDuty and Security Hub

GuardDuty detects suspicious activity using logs and threat intelligence.

Security Hub aggregates security findings and compliance checks from AWS and partner tools.

## Systems Manager

Systems Manager helps manage EC2 and hybrid servers.

Useful features:

- Session Manager for shell access without opening SSH.
- Parameter Store.
- Patch Manager.
- Run Command.
- Automation documents.

## CI/CD Services

Know the names even if you have not used them deeply:

- CodeCommit: source repository service.
- CodeBuild: build/test service.
- CodeDeploy: deployment automation.
- CodePipeline: pipeline orchestration.

In many companies, AWS workloads are deployed using GitHub Actions, GitLab CI, Jenkins, Terraform, CloudFormation, or CDK instead.

## CloudFormation and CDK

CloudFormation is infrastructure as code using templates.

CDK lets you define AWS infrastructure using programming languages and synthesizes CloudFormation templates.

Interview point: infrastructure as code gives repeatable environments, version control, review, rollback, and less manual console drift.

Official references:

- https://docs.aws.amazon.com/AmazonRDS/latest/UserGuide/Welcome.html
- https://docs.aws.amazon.com/AmazonCloudWatch/latest/monitoring/WhatIsCloudWatch.html
- https://docs.aws.amazon.com/awscloudtrail/latest/userguide/cloudtrail-user-guide.html
- https://docs.aws.amazon.com/kms/latest/developerguide/overview.html
- https://docs.aws.amazon.com/route53/latest/developerguide/Welcome.html
- https://docs.aws.amazon.com/AmazonCloudFront/latest/DeveloperGuide/Introduction.html
