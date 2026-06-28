# 02 - IAM

IAM controls who can access AWS resources and what actions they can perform.

## IAM Building Blocks

- User: long-term identity for a person or application. Prefer IAM Identity Center for workforce access in real organizations.
- Group: collection of users with shared permissions.
- Role: temporary identity assumed by AWS services, users, or external identities.
- Policy: JSON document that allows or denies actions on resources.
- Permission boundary: maximum permissions an identity can receive.
- Trust policy: defines who can assume a role.

## Policy Structure

IAM policies contain:

- Effect: `Allow` or `Deny`
- Action: API operation, for example `s3:GetObject`
- Resource: target ARN
- Condition: optional restrictions, for example source IP, MFA, tag, VPC endpoint

Example:

```json
{
  "Version": "2012-10-17",
  "Statement": [
    {
      "Effect": "Allow",
      "Action": "s3:GetObject",
      "Resource": "arn:aws:s3:::my-bucket/*"
    }
  ]
}
```

## Policy Evaluation Logic

The most important rule: explicit deny overrides allow.

Basic flow:

1. By default, access is denied.
2. AWS checks all applicable policies.
3. If any policy has explicit deny, the request is denied.
4. If at least one applicable policy allows and no explicit deny exists, the request can be allowed.
5. Boundaries, service control policies, session policies, and resource policies can further limit access.

## Role vs User

Use roles for applications and AWS services because roles provide temporary credentials. Example: an EC2 instance should access S3 using an IAM role attached through an instance profile, not hardcoded access keys.

## Identity-Based vs Resource-Based Policies

- Identity-based policy: attached to user, group, or role.
- Resource-based policy: attached to resource, for example S3 bucket policy, Lambda resource policy, SQS queue policy.

## Practical Security Rules

- Follow least privilege.
- Never hardcode access keys.
- Use IAM roles for EC2, Lambda, ECS tasks, EKS service accounts, and CI/CD.
- Enable MFA for human admin access.
- Rotate long-term credentials if they are unavoidable.
- Use CloudTrail to audit API calls.
- Use Access Analyzer to find unintended public or cross-account access.

## Common Interview Examples

Q: EC2 needs to read from S3. What do you do?
A: Create an IAM role with `s3:GetObject` permission, attach it to EC2 through an instance profile, and avoid static keys.

Q: Lambda needs to write logs.
A: Attach an execution role with CloudWatch Logs permissions.

Q: User has allow for S3 but still cannot access the object. Why?
A: Possible explicit deny, bucket policy deny, KMS key policy issue, permission boundary, SCP, wrong resource ARN, missing object-level permission, VPC endpoint policy, or Block Public Access.

Q: What is cross-account access?
A: One account grants another account permission, commonly by allowing a trusted principal to assume an IAM role.

Official references:

- https://docs.aws.amazon.com/IAM/latest/UserGuide/reference_policies_evaluation-logic.html
- https://docs.aws.amazon.com/IAM/latest/UserGuide/id_roles.html
- https://docs.aws.amazon.com/IAM/latest/UserGuide/access_policies.html
