# 10 - Practical AWS Labs to Rehearse

Do these only in a personal AWS account if you are allowed. Some resources can cost money. For interview prep, even verbally explaining the commands and cleanup is useful.

## Lab 1: IAM Role for EC2 to Access S3

Goal: avoid hardcoded credentials.

Steps:

1. Create S3 bucket.
2. Create IAM policy allowing `s3:ListBucket` on bucket and `s3:GetObject` on objects.
3. Create IAM role trusted by EC2.
4. Attach policy to role.
5. Attach role to EC2 instance.
6. From EC2, run:

```bash
aws s3 ls s3://your-bucket-name
```

Interview explanation: EC2 receives temporary credentials through instance metadata service and uses the role permissions.

Cleanup: terminate EC2, delete bucket objects/bucket, delete role/policy.

## Lab 2: Static Website on S3 + CloudFront

Goal: serve static frontend safely.

Steps:

1. Upload `index.html` to S3.
2. Keep bucket private.
3. Create CloudFront distribution with S3 origin.
4. Use Origin Access Control so CloudFront can read S3.
5. Add custom domain/certificate if needed.

Interview explanation: CloudFront caches content globally; S3 remains private.

Cleanup: disable/delete distribution, empty/delete bucket.

## Lab 3: API Gateway + Lambda + DynamoDB

Goal: serverless CRUD-style API.

Architecture:

```text
Client -> API Gateway -> Lambda -> DynamoDB
```

Things to explain:

- API Gateway handles HTTP endpoint and auth/throttling.
- Lambda contains business logic.
- Lambda execution role allows DynamoDB actions.
- DynamoDB stores items.
- CloudWatch stores logs.

Debug checklist:

- API Gateway integration type.
- Lambda resource policy allows API Gateway invoke.
- Lambda timeout/memory.
- DynamoDB table name environment variable.
- IAM permissions.
- CloudWatch logs.

## Lab 4: SQS Worker

Goal: decouple producer and consumer.

Architecture:

```text
Producer -> SQS -> Lambda worker -> Database/S3
```

Important settings:

- Visibility timeout should be longer than processing time.
- Configure DLQ with max receive count.
- Use idempotency key to avoid duplicate side effects.
- Alarm on DLQ messages.

Interview explanation: SQS absorbs spikes and lets workers process at their own pace.

## Lab 5: Docker Image to ECR

Goal: prove container deployment basics.

Commands:

```bash
aws ecr create-repository --repository-name demo-app
aws ecr get-login-password --region ap-south-1 | docker login --username AWS --password-stdin <account-id>.dkr.ecr.ap-south-1.amazonaws.com
docker build -t demo-app .
docker tag demo-app:latest <account-id>.dkr.ecr.ap-south-1.amazonaws.com/demo-app:latest
docker push <account-id>.dkr.ecr.ap-south-1.amazonaws.com/demo-app:latest
```

Interview explanation: ECR is the image registry; ECS/EKS pulls images from ECR using IAM permissions.

Cleanup: delete ECR repository/images.

## Lab 6: EKS Practical Talking Flow

Even if you do not create a cluster, know this flow:

1. Create EKS cluster.
2. Create node group or Fargate profile.
3. Configure `kubectl`.
4. Create Kubernetes Deployment using image from ECR.
5. Create Service.
6. Use Ingress/ALB Controller for public HTTP.
7. Configure IRSA for AWS permissions.
8. Monitor pods, logs, events, and load balancer health.

Useful commands:

```bash
kubectl get nodes
kubectl get pods -A
kubectl describe pod <pod-name>
kubectl logs <pod-name>
kubectl get svc
kubectl get ingress
```

## Lab 7: Bedrock RAG Verbal Architecture

Goal: explain generative AI project confidently.

Architecture:

```text
Documents in S3
-> ingestion/chunking
-> embeddings model in Bedrock
-> vector store
-> user question
-> retrieve relevant chunks
-> Bedrock foundation model
-> answer with citations
```

Cross-question answers:

- Fresh/private knowledge: use RAG.
- Style/task behavior: consider fine-tuning if supported and data is available.
- Safety: use guardrails, IAM, logging, input validation, and output filtering.
- Cost: cache common answers, choose smaller model where possible, limit tokens.

## Cleanup Mindset

Always mention cleanup in interviews when discussing practical AWS:

- Delete unused EC2 instances, NAT gateways, load balancers, EKS clusters, SageMaker endpoints.
- Empty and delete test S3 buckets.
- Delete ECR images.
- Remove IAM users/access keys created for testing.
- Check billing dashboard.
